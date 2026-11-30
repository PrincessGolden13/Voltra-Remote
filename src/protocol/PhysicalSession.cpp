#ifdef VOLTRA_PHYSICAL
#include "PhysicalSession.h"
#include "FrameBuilder.h"
#include "VoltraGattProfile.h"
#include "WeightLimits.h"
#include "RuntimeTarget.h"
#include "DeviceWeightProfile.h"
#include "TwinTelemetry.h"
#include "diagnostics/EventLog.h"
#include <algorithm>
#include <Arduino.h>
namespace voltra {
namespace {
constexpr uint16_t base=0x3e86, chains=0x3e87, eccentric=0x3e88, motor=0x3e89, workout=0x4fb0;
constexpr uint16_t position=0x3e82, offset=0x506a, unit=20590, twin=20844, maxForce=21268;
constexpr uint16_t remoteCoworker=21023, pairedDevice=21605;
constexpr uint16_t lastCoworkerRole=21560,peerAutoLoadStatus=21569;
// Measured wire weight, not the changing target shown by the main VOLTRA LCD.
// Keep one isolated diagnostic probe; never substitute it for the live target.
constexpr uint16_t liveWireWeight=0x3e83;
// Keep the widths of legacy optional parameters so mixed readbacks can
// still be decoded. The Live force stream does not query these registers.
constexpr uint16_t motorTarget=20859, coworkerForceSum=21429;
constexpr uint16_t inverse=21424, extraMode=21446, chainsPercent=21722, eccentricPercent=21456;
// kirby6365/voltra_remote 8e1ea1c: polled uint8 switches, absent from older CSV.
constexpr uint16_t mountain=0x556f, accessoryDisplayPercent=0x5569;
constexpr uint16_t legacyChainsPercent=20873, legacyEccentricPercent=20874;
constexpr uint16_t autoLoadEnabled=21272, autoLoadSafetyEnabled=21389, autoLoadStatus=21447;
// Android da514d2 catalog and kirby 8e1ea1c capture: uint16 ms, 3000..0.
// Optional display telemetry; never infer load completion from zero alone.
constexpr uint16_t autoLoadCountdown=21448;
// Android da514d2 catalog: uint8 seconds, 3..15. Read-only display policy.
constexpr uint16_t idleToRestDuration=21444;
constexpr uint64_t idleSettingFreshMs=30000,idleSettingReadAfterMs=1000;
constexpr int autoLoadCountdownMaximumMs=3000;
constexpr uint64_t autoLoadPollIntervalMs=250,autoLoadCountdownFreshMs=500;
constexpr int autoLoadCountdownPhase=12;
constexpr unsigned twinCountdownProbeLimit=3;
// kirby 8e1ea1c captured Auto Load remaining in mode 35 after completion.
// Status 13 is still engaging; only 14 permits the loaded base-register path.
constexpr int autoLoadMotorMode=35, autoLoadWaiting=11, autoLoadComplete=14;
// Steven 1c14860 native paired controller capture. These are exact words,
// not a mask over arbitrary motor flags; ordinary paired 0/1 echoes are valid.
constexpr int pairedUnloaded=0x0100, pairedLoaded=0x0101;
constexpr int pairedAutoMode=0x2003, pairedAutoComplete=15;
// Steven 1c14860 captured AA13{1} every500ms while the primary was loaded,
// and queued one after AA12. Its purpose is unknown; repeat the observed state
// query cadence only, never the Auto Load trigger or a motor command.
constexpr uint64_t pairedRefreshIntervalMs=500;
constexpr uint16_t childLock=20772, otaState=21476, battery=20013;
constexpr uint16_t mountLock=20642, voidLock=21224;
constexpr uint16_t fitnessRestTime=21377; // Android da514d2 catalog: uint16 seconds; read only here.
// Android da514d2: AUTO_UNLOAD_HOLDING_TIME, uint8 0..10. Official Cortex
// training-control documents seconds and zero=off. Read only, never a write.
constexpr uint16_t autoUnloadHoldTime=21525;
// Black, Oct 24: user released/resecured mount, 2 -> 1 -> 2.
// See docs/DROPSETS_UNITS_2026_10_24.md. Do not interpret other values.
constexpr int securedMount=2, releasedMount=1;
// Android da514d2 paramInfo.csv defines EP_VOID_LOCK's default as 0; Black's
// successful Oct 24 profile reported 6. Nov 18 report bb697e8f shows fresh 0
// being refused despite the other known readiness fields. This exact allowlist
// is a bounded default/observed-profile inference, NOT a decoded bitmask.
// Missing/stale/other values remain blocked. Never write the lock or its mask.
constexpr int defaultVoidLock=0, observedVoidLock=6;
// Black, Oct 31: OTA_STATUS=0x0105 while the user confirmed an update was
// ready to install and Weight Training remained open. Pending availability
// is not an active installation. No other nonzero status is authorized here.
constexpr int otaIdleStatus=0, otaUpdateAvailableStatus=0x0105;
constexpr int cableZeroToleranceCm=1; // Integer-cm quantization; source capture 37/38 cm at rest.
constexpr uint64_t stateFreshMs=2000, writeConfirmationMs=3000;
// Display counters arrive less frequently than motion. Expire each source
// independently without changing the control/readiness freshness windows.
constexpr uint64_t twinCounterDisplayMs=10000;
// A bounded unloaded transaction can contain several individually confirmed
// writes. Keep critical polls ahead of it; never retry a timed-out step.
constexpr uint64_t settingsDeadlineMs=10000, criticalPollIntervalMs=1300;
// A joining device can leave Weight Training before it reports its Twin role.
// Observe the relationship for a limited time before treating it as a normal exit.
constexpr uint64_t workoutExitTwinWindowMs=8000, workoutExitIdlePollMs=500;
constexpr unsigned workoutExitTwinReads=6;
// Read-only initial activation discovery is part of bootstrap readiness. A
// missing reply gets a small paced budget, never an unbounded priority loop.
constexpr unsigned activationInitialReadAttempts=3;
constexpr uint64_t activationRetryIntervalMs=criticalPollIntervalMs;
// Send the latest explicit setting after a short pause in rotary input.
constexpr uint64_t settingsQuietMs=100;
// Read the parameter after settling; a transient asynchronous settings echo is
// not enough (the derived accessory pair can revert about 100 ms later).
constexpr uint64_t settingsSettleMs=250;
constexpr uint64_t motionFreshMs=500;
// SDK 79f6c55 stream units: mm, mm/s, tenths of pounds. Tunable detection
// policy, not a device safety interlock. Require extension and tension for RP.
constexpr int stationarySpeedMmPerSec=20, heldExtensionMm=20, heldForceTenthsLb=20;
// Conservative remote policy, not a VOLTRA interlock or inferred ROM length.
// A queued automatic edit cannot survive measurable drift from its still window.
constexpr int automaticWindowDriftMm=10;
constexpr uint16_t telemetrySubscribe=20867;
constexpr uint16_t telemetryRate=20866;
// Android da514d2 parameter catalog: maximum fitness notification rate, 5–50 Hz.
constexpr uint8_t telemetryHz=50;
// Restore the catalogued default subscription. Nonzero custom masks produced
// AA94 on Black, not the AA81 layout used by the source-validated WT decoder.
// SDK 79f6c55 / Android da514d2 both encode this reset; no resistance changes.
constexpr uint32_t fitnessNotificationMask=0;
// Bounded capture counters are independent of the BLE/control state machine.
constexpr unsigned traceCountLimit=9999;
void countTrace(unsigned& value) {
    if(value<traceCountLimit) ++value;
}
// HA/Android pace bootstrap at 90 ms. Their captured VOLTRA connect-request
// deadline is ~5 s from radio connection; a 3 s post-HELLO wait plus full GATT
// discovery exceeded it on this remote. Keep every bootstrap step nonblocking.
constexpr uint64_t helloSettleMs=90, initPacingMs=90, readPacingMs=90;
// Android da514d2 normalizedFitnessMode and kirby 8e1ea1c use the low
// byte of the uint16 motor report. Black reported 0x0100 on Oct 31 while
// in Weight Training. Accept only the observed high-byte variant (0 or 1),
// not arbitrary upper bits. Keep the full raw value in values_/diagnostics.
std::optional<int64_t> motorMode(int64_t raw) {
    constexpr int64_t supportedReportBits=0x01ff, modeMask=0x00ff;
    if(raw<0 || (raw & ~supportedReportBits)!=0) return {};
    return raw & modeMask;
}
// Only catalogued widths. Unknown/truncated reports are rejected atomically.
int width(uint16_t id) {
    switch(id) {
    case 0x4fb0: case 0x4e2d: case 0x1b5d: case 20844: case 20772: case 20566:
    case 0x5103: case 0x5106: case 0x538d: case 0x53c7: case 0x53c9: case 0x53c6:
    case 0x5182: case 0x53b6: case 0x52e3: case 0x52ca: case 0x5102: case 0x4ee1:
    case 21007: case 21424: case 21272: case 21273: case 21716: case 20642:
    case mountain: case accessoryDisplayPercent: case autoUnloadHoldTime:
    case lastCoworkerRole: case peerAutoLoadStatus: case idleToRestDuration: return 1;
    case 0x3e82: case 0x3e83: case 0x3e86: case 0x3e87: case 0x3e88: case 0x3e89:
    case 0x506a: case 21268: case 21476: case 21534: case 0x53c8: case 20873: case 20874:
    case 0x5362: case 0x53b7: case 0x5011: case 0x5467: case 21377: case motorTarget: case coworkerForceSum:
    case 21002: case 21003: case 21004: return 2; // BLE interval reports, Android capture.
    case 20590: case 21023: case 0x5165: case 0x5355: case 0x53cf:
    case 21028: case 21722: case 21456: case 21224: case telemetrySubscribe: return 4;
    case pairedDevice: return 8;
    default:return 0;
    }
}
uint16_t u16(const Bytes& b,size_t i) { return uint16_t(b[i])|uint16_t(b[i+1])<<8; }
}
PhysicalSession::PhysicalSession(BleTransport& transport,const std::array<uint8_t,16>& identity,
                                 std::optional<std::array<uint8_t,6>> helloIdentity)
    : transport_(transport),identity_(identity) {
    if(helloIdentity) helloIdentity_=*helloIdentity;
    else std::copy_n(identity.begin(),helloIdentity_.size(),helloIdentity_.begin());
}
void PhysicalSession::setSelectedAddress(std::string address) {
    const auto selected=parseDeviceAddress(address);
    if(selected!=selectedAddress_) standaloneForce_.reset();
    if(selected!=selectedAddress_) {
        if(twinStairsIntent_) cancelWrites("Drop stopped: connection changed");
        clearTwinStairsBoundary();clearTwinMeasuredForce();
    }
    if(primaryPeer_ && selected!=selectedAddress_) invalidatePrimaryRoute("VOLTRA identity changed; reconnect");
    selectedAddress_=selected;
}
bool PhysicalSession::setReadOnlyProbe(bool enabled) {
    if(enabled==readOnlyProbe_) return true;
    // Discovery can promote only an accepted standalone endpoint or a fresh
    // own-matched primary. Per-command readiness remains independent.
    if(!enabled && connected_ && (!accepted_ || (!standalone() && !primaryTwinFresh()))) return false;
    cancelWrites("");standaloneForce_.reset();
    clearTwinStairsBoundary();
    clearTwinMeasuredForce();
    readOnlyProbe_=enabled;
    updateReport();
    return true;
}
bool PhysicalSession::prepareConnection() {
    if(helloPrepared_) return true; // Repeated preparation never repeats hello.
    if(connected_ || accepted_ || bootstrap_!=0) return false;
    helloPrepared_=sendHello(true);
    return helloPrepared_;
}
void PhysicalSession::connectionChanged(bool connected) {
    const bool prepared=connected && helloPrepared_;
    helloPrepared_=false;
    if(bleTrace_) {
        if(connected) {
            countTrace(bleTrace_->links);
            bleTrace_->rate.reset();bleTrace_->mask.reset();
            bleTrace_->returnMarkers=bleTrace_->returnEndpoints=0;
            bleTrace_->returnGate.clear();
        }
        else if(accepted_ && (!readOnlyProbe_ || !bleTrace_->workoutLink || bleTrace_->workoutLink==bleTrace_->links))
            bleTrace_->lastState=bleTraceState();
    }
    if(!connected) selectedAddress_.reset();
    connected_=connected;accepted_=activated_=false; bootstrap_=prepared ? 1 : 0;backgroundRead_=infoRead_=0;sequence_=0;pollAt_={};
    activationKnown_=false;activationReadAttempts_=0;activationReadAt_=activationStatusAt_=0;
    connectionClockPending_=connected;
    diagnosticFrames_=diagnosticVersions_=0;
    connectedAt_=now_;lastWrite_=reportRevision_=0;
    for(auto& parser:parsers_) parser.reset();fragmentAt_={};
    values_.clear();directMotor_.reset();directIdle_.reset();directWorkout_.reset();mountReleasedAt_.reset();seen_.clear();report_={};firmware_.clear();
    twinStatus_.reset();primaryPeer_.reset();primaryRouteRevoked_=false;pairedMotorFamily_.reset();twinStatusAt_=twinTopologyAt_=twinPollAt_=0;
    twinObserved_=twinReplyOwnMatch_=twinReplyAccepted_=twinReplySeen_=false;twinReplyBytes_=0;
    twinReplyDiagnostic_.clear();twinDiagnosticAt_=0;
    pairedReadSupported_=autoUnloadReadSupported_=false;
    autoLoadCountdownProbed_=autoLoadCountdownSupported_=false;autoLoadPollAt_=0;
    twinCountdownPhaseAt_.reset();twinCountdownProbes_=0;
    pairedRefreshAt_=0;pairedRefreshPending_=pairedDirectRefreshSent_=false;
    singleAutoFollowup_=SingleAutoFollowup::None;
    liveWeightProbed_=false;standaloneForce_.reset();
    runtimeTargetFrames_=0;runtimeTargetSource_=0;runtimeTargetBytes_=0;runtimeTargetShapeValid_=false;
    waitingWrite_.reset();
    writes_.clear();target_.reset();telemetrySubscribed_=false;entryHandled_=targetClockPending_=false;
    trainingSeen_=standaloneTrainingSeen_=twinReentryPending_=twinReentryAllowed_=false;
    standaloneTwinJoinedAt_.reset();
    workoutExitCheck_.reset();
    targetImmediate_=false;
    telemetryAt_=unitSwitchAt_=0;commandFailed_=false;intentUnit_.reset();intentInterpretation_.reset();intentMaximum_.reset();intentDisplay_.reset();
    intentBaseAccessories_.reset();
    deviceSet_.reset();deviceRep_.reset();completedSets_.reset();completedReps_.reset();
    clearTwinDisplayTelemetry();
    twinStairsCompleted_.reset();twinStairsMotionRevision_=twinStairsRepRevision_=twinStairsRepAt_=0;
    twinStairsIntent_.reset();twinStairsDispatched_=false;
    twinAa81Tails_={};
    twinB4CounterFrames_=twinAa81Seen_=twinAa81Decoded_=0;
    twinAa81LastBytes_=twinAa81LastProtocol_=0;
    twinAa80Seen_=twinAa80Decoded_=0;twinAa80LastBytes_=0;twinAa80LastStatus_=-1;
    closedSet_.reset();setEndRevision_=setEndedAt_=0;
    motionAt_=motionRevision_=repAt_=repRevision_=telemetryLogAt_=0;
    motionPosition_=motionVelocity_=motionForce_=0;motionPhase_=0;completedRep_=0;repSet_.reset();intentLoaded_=false;liveIntent_.reset();
    boundarySet_.reset();
    clearRepBoundary();automaticWeightWindow_.reset();
    peerMotionVelocity_=0;pairedMotion_=pairedMotionUsableForEdit_=false;
    workoutStatus_.reset();telemetryHeaders_=telemetrySetup_=0;
    telemetryTypes_={};rawTelemetryHeaders_=0;
    // Preparation can precede blocking optional-stream setup. Start its pacing
    // on the next fresh loop, never from the discovery loop's old timestamp.
    bootstrapWriteJustCompleted_=prepared;
    if(connected) {connectionFailure_=false;status_="Opening VOLTRA session...";}
    else if(!connectionFailure_) status_="Connection lost";
}
std::optional<int64_t> PhysicalSession::fresh(uint16_t id) const {
    const auto it=values_.find(id);
    if(it==values_.end() || now_<it->second.at || now_-it->second.at>stateFreshMs) return {};
    return it->second.value;
}
std::optional<int64_t> PhysicalSession::freshMotorMode() const {
    const auto raw=fresh(motor);
    return raw ? decodeMotorMode(*raw) : std::nullopt;
}
std::optional<int64_t> PhysicalSession::freshDirectMotorMode() const {
    if(!directMotor_ || now_<directMotor_->at || now_-directMotor_->at>stateFreshMs) return {};
    return decodeMotorMode(directMotor_->value);
}
bool PhysicalSession::updateAllowsControls() const {
    const auto state=fresh(otaState);
    return state==otaIdleStatus || state==otaUpdateAvailableStatus;
}
const char* PhysicalSession::updateBlockReason() const {
    return fresh(otaState) ? "Check VOLTRA update status" : "Reading VOLTRA update status";
}
uint16_t PhysicalSession::percentParameter(bool magic) const {
    // Black returns zero in both legacy fields even with active 20% modifiers.
    // Missing modern data is unknown, never a reason to use those legacy zeros.
    return magic ? chainsPercent : eccentricPercent;
}
bool PhysicalSession::modifiersKnown() const {
    const auto c=fresh(chains),e=fresh(eccentric),direction=fresh(inverse),interpretation=fresh(extraMode);
    const auto curve=fresh(mountain);
    if(!c || !e || *c<0 || *e<0 || !direction || (*direction!=0 && *direction!=1) ||
       !curve || (*curve!=0 && *curve!=1) || (*curve==1 && *direction==1) ||
       !interpretation || *interpretation!=0 ||
       (fresh(accessoryDisplayPercent)!=0 && fresh(accessoryDisplayPercent)!=1)) return false;
    if(fresh(accessoryDisplayPercent)==1) {
        for(const bool magic:{true,false}) {
            const auto pct=fresh(percentParameter(magic));
            if(!pct || *pct<0 || *pct>30000) return false;
        }
    }
    return true;
}
bool PhysicalSession::settingsReady() const {
    const auto m=freshMotorMode();
    return controlContextReady() && m && (*m==0 || *m==4) && (!workoutStatus_ || *workoutStatus_==0);
}
bool PhysicalSession::controlContextReady() const {
    const auto u=fresh(unit),maximum=fresh(maxForce);
    return !readOnlyProbe_ && !workoutExitCheck_ && connected_ && accepted_ && (standalone() || primaryTwinFresh()) &&
        fresh(workout)==1 && u && (*u==0 || *u==1) && maximum && *maximum>0 &&
        fresh(base).has_value() && fresh(childLock)==0 && updateAllowsControls() && modifiersKnown() && controlObservationsCurrent();
}
bool PhysicalSession::loadSafetyStatusSupported() const {
    const auto value=fresh(voidLock);
    return value && (*value==defaultVoidLock || *value==observedVoidLock);
}
bool PhysicalSession::autoLoadConfigurationReady() const {
    if(fresh(autoLoadEnabled)!=1 || fresh(autoLoadSafetyEnabled)!=1) return false;
    if(standalone()) return true;
    return primaryTwinFresh() && values_.at(autoLoadEnabled).at>twinTopologyAt_ &&
        values_.at(autoLoadSafetyEnabled).at>twinTopologyAt_;
}
bool PhysicalSession::liveWeightReady() const {
    // The source-validated loaded-idle register path changes base only. Mode 5
    // needs a load reassertion in another remote's capture; do not do that here.
    const auto m=freshMotorMode();
    const bool loaded=m==1 || (m==(twinObserved_ ? pairedAutoMode : autoLoadMotorMode) &&
        fresh(autoLoadStatus)==(twinObserved_ ? pairedAutoComplete : autoLoadComplete));
    // Bulk settings pushes can echo idle mode 1 during an active mode-5 set
    // (kirby 8e1ea1c PROTOCOL.md). They must not authorize the idle-only path.
    return controlContextReady() && freshDirectMotorMode()==m && fresh(mountLock)==securedMount && fresh(voidLock)==observedVoidLock &&
        loaded && (!workoutStatus_ || *workoutStatus_==2 || *workoutStatus_==3) &&
        (fresh(accessoryDisplayPercent)==0 || (*fresh(chainsPercent)%100==0 && *fresh(eccentricPercent)%100==0));
}
bool PhysicalSession::pairedManualWeightReady() const {
    const auto m=freshMotorMode();
    return primaryTwinFresh() && controlContextReady() && report_.loadStateKnown && report_.loaded &&
        !report_.autoLoadArmed && (m==1 || m==5) && freshDirectMotorMode()==m &&
        fresh(mountLock)==securedMount && loadSafetyStatusSupported() && controlObservationsCurrent(true) &&
        fresh(autoLoadStatus)==0 && pairedMotion_ && pairedMotionUsableForEdit_ && motionAt_ && motionAt_>twinTopologyAt_ && now_>=motionAt_ &&
        now_-motionAt_<=motionFreshMs && std::abs(motionVelocity_)<=stationarySpeedMmPerSec &&
        std::abs(peerMotionVelocity_)<=stationarySpeedMmPerSec;
}
bool PhysicalSession::pairedStairsSupported() const {
    const auto m=freshMotorMode();
    // Albert c4f2884 permits Primary base-only edits in ordinary loaded 1/5.
    // Steven 1c14860 routes Twin weight to 3e86 and excludes Twin from its
    // motor reassertion. No Auto/unknown motor profile is admitted here.
    return primaryTwinFresh() && controlContextReady() && m &&
        (*m==0 || *m==4 || *m==1 || *m==5) && freshDirectMotorMode()==m &&
        fresh(autoLoadStatus)==0 && fresh(mountLock)==securedMount &&
        loadSafetyStatusSupported() && controlObservationsCurrent(true);
}
std::optional<PhysicalSession::TwinStairsContext> PhysicalSession::twinStairsContext() const {
    const auto m=freshMotorMode();
    if(!pairedStairsSupported() || !report_.loadStateKnown || !report_.loaded || report_.autoLoadArmed ||
       (m!=1 && m!=5) || twinWorkoutPhase_!=TwinWorkoutPhase::InProgress || now_<=twinTopologyAt_) return {};
    return TwinStairsContext{*fresh(motor),*fresh(unit),*fresh(base),twinTopologyAt_};
}
bool PhysicalSession::twinStairsWindowCurrent(const TwinStairsWindow& window) const {
    const auto context=twinStairsContext();
    return context && *context==window.context && twinStairsMotion_ &&
        twinStairsMotion_->context==*context && twinStairsMotion_->count==window.count &&
        twinStairsMotion_->phase==0 && now_>=window.at && now_-window.at<=motionFreshMs &&
        now_>=twinStairsMotion_->at && now_-twinStairsMotion_->at<=motionFreshMs &&
        std::abs(twinStairsMotion_->velocity)<=stationarySpeedMmPerSec &&
        std::abs(twinStairsMotion_->peerVelocity)<=stationarySpeedMmPerSec &&
        std::abs(twinStairsMotion_->position-window.position)<=automaticWindowDriftMm &&
        std::abs(twinStairsMotion_->peerPosition-window.peerPosition)<=automaticWindowDriftMm;
}
void PhysicalSession::clearTwinStairsBoundary() {
    twinStairsMotion_.reset();twinStairsProgress_.reset();twinStairsReturn_.reset();
    twinStairsSettlement_.reset();twinStairsWindow_.reset();
}
void PhysicalSession::completeTwinStairsEndpoint() {
    const auto context=twinStairsContext();
    if(!context || !twinStairsSettlement_ || !twinStairsProgress_ || !twinStairsReturn_ || !twinStairsMotion_) return;
    const auto& settlement=*twinStairsSettlement_;
    const auto& motion=*twinStairsMotion_;
    if(!(settlement.context==*context) || !(twinStairsProgress_->context==*context) ||
       !(twinStairsReturn_->context==*context) || !(motion.context==*context) ||
       !(settlement.count==twinStairsProgress_->count) || !(settlement.count==twinStairsReturn_->count) ||
       !(settlement.count==motion.count) || motion.phase!=0 ||
       now_<settlement.at || now_-settlement.at>motionFreshMs ||
       now_<twinStairsReturn_->at || twinStairsReturn_->at<twinStairsProgress_->pullAt ||
       now_<motion.at || now_-motion.at>motionFreshMs ||
       std::abs(motion.velocity)>stationarySpeedMmPerSec || std::abs(motion.peerVelocity)>stationarySpeedMmPerSec) return;
    twinStairsWindow_=TwinStairsWindow{motion.count,motion.position,motion.peerPosition,now_,*context};
    twinStairsCompleted_=motion.count;twinStairsRepAt_=now_;++twinStairsRepRevision_;
    twinStairsProgress_.reset();twinStairsReturn_.reset();twinStairsSettlement_.reset();
    diagnostic("Twin rep endpoint set="+std::to_string(motion.count.set)+" rep="+std::to_string(motion.count.rep));
}
void PhysicalSession::observeTwinStairsReturn(const Frame& f) {
    const auto& p=f.payload;
    if(f.type!=0x04 || p.size()!=61 || p[0]!=0x82 || p[1]!=0x3b) return;
    const auto context=twinStairsContext();
    // AA82 return is a marker, not an endpoint. Require a pull from this
    // uninterrupted paired stream before accepting its exact reported count.
    if(!context || (p[2]!=1 && p[2]!=2)) {
        if(twinStairsIntent_) cancelWrites("Drop stopped: rep unavailable");
        clearTwinStairsBoundary();return;
    }
    if(p[2]==1) {
        if(twinStairsIntent_) cancelWrites("Drop stopped: movement resumed");
        twinStairsWindow_.reset();twinStairsReturn_.reset();twinStairsSettlement_.reset();return;
    }
    const TwinStairsRep count{u16(p,4),uint32_t(u16(p,6))};
    const auto* endpoint=twinStairsIntent_ ? &*twinStairsIntent_ : twinStairsWindow_ ? &*twinStairsWindow_ : nullptr;
    if(endpoint && !(endpoint->count==count)) {
        if(twinStairsIntent_) cancelWrites("Drop stopped: rep changed");
        clearTwinStairsBoundary();return;
    }
    if(count.rep<1 || count.rep>10000 || !twinStairsProgress_ ||
       !(twinStairsProgress_->context==*context) || !(twinStairsProgress_->count==count) ||
       !twinStairsMotion_ || now_<twinStairsMotion_->at || now_-twinStairsMotion_->at>motionFreshMs) {
        if(!endpoint) clearTwinStairsBoundary();
        return;
    }
    twinStairsReturn_=TwinStairsReturn{count,now_,*context};
    completeTwinStairsEndpoint();
}
void PhysicalSession::observeTwinStairsMotion(const Frame& f) {
    const auto counters=decodeExtendedTwinCounters(f);
    const auto context=twinStairsContext();
    const auto& p=f.payload;
    // Reuse the exact paired sensor contract (Albert c4f2884, protocol285-299),
    // not a displayed sum. Both original triplets must be present and valid.
    const bool sensors=counters && u16(p,11)!=0xffff && u16(p,13)!=0xffff &&
        u16(p,46)!=0xffff && u16(p,48)!=0xffff &&
        u16(p,11)<=maximumCableForceTenthsLb && u16(p,46)<=maximumCableForceTenthsLb &&
        u16(p,11)+u16(p,46)<=maximumCableForceTenthsLb;
    if(!context || !sensors) {
        if(twinStairsIntent_) cancelWrites("Drop stopped: paired motion unavailable");
        clearTwinStairsBoundary();return;
    }
    TwinStairsMotion next{{counters->set,counters->rep},counters->phase,u16(p,13),u16(p,48),
        int16_t(u16(p,15)),int16_t(u16(p,50)),now_,*context};
    const auto previous=twinStairsMotion_;
    const bool continuous=previous && previous->context==*context && now_>=previous->at &&
        now_-previous->at<=motionFreshMs;
    // Captures c3520b52/aef2014a: pull/transition carry n-1, then return and
    // idle carry n. Only that adjacent advance within this observed pull can
    // preserve progress; AA82 already reports n when return starts.
    const bool adjacentReturn=continuous && twinStairsProgress_ &&
        twinStairsProgress_->context==*context && twinStairsProgress_->count==next.count &&
        previous->count.set==next.count.set && previous->count.rep+1==next.count.rep &&
        (previous->phase==1 || previous->phase==2) && next.phase==3;
    if(!continuous || (!(previous->count==next.count) && !adjacentReturn)) {
        if(twinStairsIntent_) cancelWrites("Drop stopped: rep changed");
        clearTwinStairsBoundary();
    }
    const bool stationary=std::abs(next.velocity)<=stationarySpeedMmPerSec &&
        std::abs(next.peerVelocity)<=stationarySpeedMmPerSec;
    if(twinStairsIntent_ && (next.phase!=0 || !stationary ||
       !(next.count==twinStairsIntent_->count) ||
       std::abs(next.position-twinStairsIntent_->position)>automaticWindowDriftMm ||
       std::abs(next.peerPosition-twinStairsIntent_->peerPosition)>automaticWindowDriftMm))
        cancelWrites("Drop stopped: movement resumed");
    if(next.phase!=0) {
        twinStairsWindow_.reset();
        if(twinStairsSettlement_) {
            twinStairsSettlement_.reset();twinStairsProgress_.reset();twinStairsReturn_.reset();
        }
    }
    const TwinStairsRep expected{next.count.set,next.count.rep+(next.phase==1 || next.phase==2 ? 1u : 0u)};
    const bool newCount=!twinStairsCompleted_ || expected.set>twinStairsCompleted_->set ||
        (expected.set==twinStairsCompleted_->set && expected.rep>twinStairsCompleted_->rep);
    if(next.phase==1) {
        twinStairsWindow_.reset();twinStairsSettlement_.reset();
        if(newCount && expected.rep<=10000 && (!twinStairsProgress_ || !(twinStairsProgress_->count==expected))) {
            twinStairsReturn_.reset();
            twinStairsProgress_=TwinStairsProgress{expected,now_,*context};
        }
    } else if(next.phase==2 && previous && previous->phase==3) {
        twinStairsProgress_.reset();twinStairsReturn_.reset();twinStairsSettlement_.reset();
    } else if(next.phase==0) {
        // Some captured return->idle reports retain negative velocity while
        // settling. Allow only this uninterrupted idle sequence for500ms;
        // either outward channel, a different rep or another phase cancels it.
        if(newCount && continuous && previous->count==next.count && previous->phase==3 &&
           twinStairsProgress_ && twinStairsProgress_->count==next.count)
            twinStairsSettlement_=TwinStairsSettlement{next.count,now_,*context};
        if(twinStairsSettlement_ && (next.velocity>stationarySpeedMmPerSec || next.peerVelocity>stationarySpeedMmPerSec ||
           !(twinStairsSettlement_->count==next.count) || !(twinStairsSettlement_->context==*context) ||
           now_<twinStairsSettlement_->at || now_-twinStairsSettlement_->at>motionFreshMs)) {
            twinStairsSettlement_.reset();twinStairsProgress_.reset();twinStairsReturn_.reset();
        }
        if(!twinStairsSettlement_) {twinStairsProgress_.reset();twinStairsReturn_.reset();}
        if(twinStairsWindow_ && (!stationary || !(twinStairsWindow_->count==next.count) ||
           std::abs(next.position-twinStairsWindow_->position)>automaticWindowDriftMm ||
           std::abs(next.peerPosition-twinStairsWindow_->peerPosition)>automaticWindowDriftMm)) twinStairsWindow_.reset();
    }
    twinStairsMotion_=next;++twinStairsMotionRevision_;
    if(next.phase==0) completeTwinStairsEndpoint();
}
void PhysicalSession::cancelWrites(const char* reason) {
    if(*reason) diagnostic(std::string("Control transaction stopped: ")+reason);
    waitingWrite_.reset();writes_.clear();target_.reset();status_=reason;
    singleAutoFollowup_=SingleAutoFollowup::None;
    twinStairsIntent_.reset();twinStairsDispatched_=false;
    automaticWeightWindow_.reset();clearRepBoundary();
    targetClockPending_=targetImmediate_=false;
    liveIntent_.reset();liveBefore_.reset();intentBaseAccessories_.reset();
    intentUnit_.reset();intentInterpretation_.reset();intentMaximum_.reset();intentDisplay_.reset();unitSwitchAt_=0;commandFailed_=*reason!=0;
}
void PhysicalSession::clearRepBoundary() {
    lastPullMarker_.reset();pendingReturn_.reset();retractingReturn_.reset();completedRepWindow_=false;
}
bool PhysicalSession::automaticWeightWindowCurrent() const {
    if(!automaticWeightWindow_) return true;
    const auto& window=*automaticWeightWindow_;
    return !pairedMotion_ && !twinObserved_ && motionAt_ && now_>=motionAt_ && now_-motionAt_<=motionFreshMs &&
        deviceSet_==window.set && deviceRep_==window.rep && motionPhase_==window.phase &&
        motionPosition_!=0xffff && motionForce_!=0xffff &&
        std::abs(motionVelocity_)<=stationarySpeedMmPerSec && std::abs(motionPosition_-window.position)<=automaticWindowDriftMm;
}
bool PhysicalSession::liveAccessoriesExpected() const {
    if(intentBaseAccessories_ && activeAccessoryAmounts()!=intentBaseAccessories_) return false;
    if(!liveIntent_ || !liveBefore_) return true;
    const auto& r=report_.settings;
    const auto expected=[&](Modifier actual,Modifier before,Modifier target,bool magic) {
        const auto same=[](Modifier a,Modifier b) {return a.percent==b.percent && a.enabled==b.enabled && (!a.enabled || a.value==b.value);};
        const auto id=actual.percent ? percentParameter(magic) : magic ? chains : eccentric;
        const bool inFlight=waitingWrite_ && waitingWrite_->first==id && fresh(id)==waitingWrite_->second && actual.percent==before.percent;
        return same(actual,before) || same(actual,target) || inFlight;
    };
    return r.magicMode==liveBefore_->magicMode &&
        expected(r.magic,liveBefore_->magic,liveIntent_->magic,true) &&
        expected(r.eccentric,liveBefore_->eccentric,liveIntent_->eccentric,false);
}
std::optional<std::array<int64_t,2>> PhysicalSession::activeAccessoryAmounts() const {
    const auto display=fresh(accessoryDisplayPercent);
    if(display!=0 && display!=1) return {};
    const auto magic=fresh(display==1 ? percentParameter(true) : chains);
    const auto eccentricAmount=fresh(display==1 ? percentParameter(false) : eccentric);
    if(!magic || !eccentricAmount || *magic<0 || *eccentricAmount<0) return {};
    return std::array<int64_t,2>{*magic,*eccentricAmount};
}
bool PhysicalSession::rawBaseWithAccessoriesFits(int pounds,const std::array<int64_t,2>& amounts) const {
    const auto maximum=fresh(maxForce),display=fresh(accessoryDisplayPercent);
    if(!maximum) return false;
    const auto accessories=amounts[0]+amounts[1];
    // Percentage registers are hundredths of a percent. Preserve the raw
    // values for the envelope instead of rounding to whole display percent.
    constexpr int wholePercentScale=10000;
    if(display==1) return pounds*(wholePercentScale+accessories)<=*maximum*wholePercentScale;
    return display==0 && pounds+accessories<=*maximum;
}
bool PhysicalSession::standalone() const {
    // October 18: the user confirmed standalone while BOTH current coworker
    // status reports were zero. Missing/stale/nonzero current reports fail closed.
    // This firmware omits the newer paired-EP field. If a device does report it,
    // require its fresh absence too; never let expiry erase a known relationship.
    // No historical role, active Twin routing or load authorization is inferred.
    const auto paired=values_.find(pairedDevice);
    return !twinObserved_ && fresh(twin)==0 && fresh(remoteCoworker)==0 &&
        (paired==values_.end() || fresh(pairedDevice)==0);
}
bool PhysicalSession::twinStatusFresh() const {
    return connected_ && accepted_ && twinStatus_ && twinReplyAccepted_ &&
        now_>=twinStatusAt_ && now_-twinStatusAt_<=stateFreshMs;
}
CurrentTwinRole PhysicalSession::currentTwinRole() const {
    // Own-matched full A7 is topology authority, as in Albert's direct client.
    // The bounded captured12/22 profile supplies current role; optional
    // coworker registers need not use the follower's enums. Historical role,
    // names and arbitrary motor flags never supply current-role proof.
    if(primaryRouteRevoked_ || !twinStatusFresh() || !selectedAddress_ || !twinReplyOwnMatch_ ||
       twinStatus_->own!=*selectedAddress_ || twinStatus_->state!=twinStatusPaired ||
       !twinStatus_->peerPresent) return CurrentTwinRole::Unknown;
    if(twinStatus_->role==TwinStatusRole::Master) return CurrentTwinRole::Master;
    if(twinStatus_->role==TwinStatusRole::Follower) return CurrentTwinRole::Follower;
    return CurrentTwinRole::Unknown;
}
bool PhysicalSession::primaryTwinFresh() const {
    return currentTwinRole()==CurrentTwinRole::Master && primaryRouteKnown() &&
        twinStatus_->peer==*primaryPeer_;
}
bool PhysicalSession::twinHandoffIdle() const {
    const auto mode=fresh(workout);
    return !busy() && currentTwinRole()==CurrentTwinRole::Follower && directIdleCurrent() &&
        directIdle_->at>twinTopologyAt_ && (mode==1 || (mode==0 && directWorkoutCurrent() && directWorkout_->at>twinTopologyAt_)) &&
        (!workoutStatus_ || *workoutStatus_==0 || *workoutStatus_==1 || *workoutStatus_==3);
}
bool PhysicalSession::directIdleCurrent() const {
    return directIdle_ && now_>=directIdle_->at && now_-directIdle_->at<=stateFreshMs &&
        fresh(motor)==directIdle_->value && fresh(autoLoadStatus)==0;
}
bool PhysicalSession::directWorkoutCurrent() const {
    return directWorkout_ && now_>=directWorkout_->at && now_-directWorkout_->at<=stateFreshMs &&
        fresh(workout)==directWorkout_->value && freshDirectMotorMode() && freshDirectMotorMode()==freshMotorMode();
}
bool PhysicalSession::primaryRouteKnown() const {
    return !primaryRouteRevoked_ && connected_ && accepted_ && selectedAddress_ && primaryPeer_.has_value();
}
void PhysicalSession::invalidatePrimaryRoute(const char* reason) {
    if(primaryPeer_ || busy()) cancelWrites(reason);
    primaryRouteRevoked_=primaryRouteRevoked_ || primaryPeer_.has_value();
    primaryPeer_.reset();pairedMotorFamily_.reset();standaloneForce_.reset();
    twinCountdownPhaseAt_.reset();twinCountdownProbes_=0;
    directIdle_.reset();directWorkout_.reset();
    pairedRefreshPending_=pairedDirectRefreshSent_=false;pairedRefreshAt_=0;
    singleAutoFollowup_=SingleAutoFollowup::None;
    clearRepBoundary();automaticWeightWindow_.reset();
    pairedMotion_=pairedMotionUsableForEdit_=false;peerMotionVelocity_=0;
    deviceSet_.reset();deviceRep_.reset();telemetryAt_=0;
    clearTwinDisplayTelemetry();
    twinAa81Tails_={};
}
void PhysicalSession::clearTwinDisplayTelemetry() {
    clearTwinStairsBoundary();
    clearTwinMeasuredForce();
    twinB4Counters_.reset();twinAa81Counters_.reset();
    twinRepPhase_.reset();twinWorkoutPhase_.reset();
    twinIdleSince_.reset();
    twinAutoPresentationEpoch_.reset();twinAutoFirstRepPending_=false;
    twinIdleSettingProbed_=false;twinIdleSettingRequest_.reset();twinIdleSetting_.reset();
}
void PhysicalSession::clearTwinMeasuredForce() {
    twinMeasuredForce_.reset();twinReturnForce_.reset();
}
std::optional<PhysicalSession::TwinMeasuredForceContext> PhysicalSession::twinMeasuredForceContext() const {
    if(readOnlyProbe_ || workoutExitCheck_ || !primaryTwinFresh() || now_<=twinTopologyAt_ || fresh(workout)!=1 ||
       twinWorkoutPhase_==TwinWorkoutPhase::Unloaded || twinWorkoutPhase_==TwinWorkoutPhase::Unloading ||
       twinWorkoutPhase_==TwinWorkoutPhase::Resting) return {};
    const auto raw=fresh(motor),units=fresh(unit),weight=fresh(base);
    // A003 is only the already-observed post-Auto presentation. It does not
    // become a known control motor state, readiness or drop evidence here.
    if(!raw || !units || !weight || (*units!=0 && *units!=1) ||
       !(twinCounterContext() || (*raw==0xa003 && twinPresentationContext()))) return {};
    for(const auto id:{motor,unit,base}) {
        const auto found=values_.find(id);
        if(found==values_.end() || found->second.at<=twinTopologyAt_) return {};
    }
    return TwinMeasuredForceContext{*raw,*units,*weight,twinTopologyAt_};
}
void PhysicalSession::observeTwinMeasuredForce(int localTenthsLb,int peerTenthsLb) {
    const auto context=twinMeasuredForceContext();
    // Albert c4f2884 voltra_link.h:118-127 validates both same-frame cable
    // measurements and their sum in 0.1 LB. This is measured force, not target
    // resistance, configured base, a doubled channel or a control capability.
    if(!context || localTenthsLb<0 || peerTenthsLb<0 || localTenthsLb>maximumCableForceTenthsLb ||
       peerTenthsLb>maximumCableForceTenthsLb || localTenthsLb+peerTenthsLb>maximumCableForceTenthsLb) {
        clearTwinMeasuredForce();return;
    }
    twinMeasuredForce_=TwinMeasuredForceObservation{localTenthsLb+peerTenthsLb,now_,*context};
    traceLiveForce();
}
void PhysicalSession::observeTwinReturnForce(const TwinDisplayCounters& count,uint8_t phase,const Bytes& p) {
    // Associate the last measured return with its native rep. Hold that
    // readout while fresh idle frames still describe the same paired return.
    // A stationary sample during an active phase continues to update Live.
    if(!twinMeasuredForce_ || u16(p,13)==0xffff || u16(p,48)==0xffff) {
        twinReturnForce_.reset();return;
    }
    if(phase==3) {twinReturnForce_=twinMeasuredForce_;return;}
    if(phase==0 && twinReturnForce_ && twinAa81Counters_ && twinRepPhase_ &&
       twinAa81Counters_->value.set==count.set && twinAa81Counters_->value.rep==count.rep &&
       (twinRepPhase_->value==3 || twinRepPhase_->value==0) &&
       twinReturnForce_->context==twinMeasuredForce_->context && now_>=twinReturnForce_->at &&
       now_-twinReturnForce_->at<=liveForceFreshMs &&
       int16_t(u16(p,15))<=stationarySpeedMmPerSec && int16_t(u16(p,50))<=stationarySpeedMmPerSec) {
        // Timestamp of the fresh idle evidence, not a new force measurement.
        twinReturnForce_->at=now_;
    } else twinReturnForce_.reset();
}
bool PhysicalSession::twinCounterContext() const {
    return !readOnlyProbe_ && primaryTwinFresh() && report_.loadStateKnown && report_.loaded &&
        !report_.autoLoadArmed && report_.revision && now_>=report_.receivedAtMs && now_-report_.receivedAtMs<=stateFreshMs;
}
bool PhysicalSession::twinPresentationContext() const {
    if(twinCounterContext()) return true;
    // Reports c3520b52/4ac675b8 show this exact post-Auto display sequence.
    // A003 remains an unknown control motor word; no low-bit normalization.
    const auto current=[&](uint16_t id) {
        const auto found=values_.find(id);
        return found!=values_.end() && found->second.at>twinTopologyAt_ && fresh(id).has_value();
    };
    return !readOnlyProbe_ && primaryTwinFresh() && twinAutoPresentationEpoch_==twinTopologyAt_ &&
        current(motor) && current(autoLoadStatus) && current(workout) &&
        (fresh(motor)==0xa003 || fresh(motor)==pairedAutoMode) && fresh(autoLoadStatus)==14 && fresh(workout)==1;
}
void PhysicalSession::observeTwinAutoPresentation() {
    if(!readOnlyProbe_ && primaryTwinFresh() && report_.loadStateKnown && report_.loaded &&
       fresh(motor)==pairedAutoMode && fresh(autoLoadStatus)==pairedAutoComplete && fresh(workout)==1 &&
       values_.at(motor).at>twinTopologyAt_ && values_.at(autoLoadStatus).at>twinTopologyAt_ &&
       values_.at(workout).at>twinTopologyAt_ && twinAutoPresentationEpoch_!=twinTopologyAt_) {
        twinAutoPresentationEpoch_=twinTopologyAt_;twinAutoFirstRepPending_=true;
    }
}
bool PhysicalSession::pollTwinIdleSetting() {
    if(busy() || !twinPresentationContext() || twinAutoFirstRepPending_ || twinIdleSettingProbed_ ||
       !twinIdleSince_ || !twinRepPhase_ || twinRepPhase_->value!=0 || now_<twinRepPhase_->at ||
       now_-twinRepPhase_->at>motionFreshMs || twinRepPhase_->at-*twinIdleSince_<idleSettingReadAfterMs) return false;
    // One isolated optional read per loaded presentation. Never retry an
    // unsupported field or join it to required safety/control responses.
    twinIdleSettingProbed_=true;twinIdleSettingRequest_=TwinIdleSettingRequest{now_,twinTopologyAt_};
    if(!read({idleToRestDuration})) twinIdleSettingRequest_.reset();
    return true;
}
const PhysicalSession::TimedTwinCounters* PhysicalSession::twinCountersForDisplay() const {
    if(!twinPresentationContext()) return nullptr;
    const auto current=[&](const auto& counter) {
        return counter && counter->at>twinTopologyAt_ && now_>=counter->at && now_-counter->at<=twinCounterDisplayMs;
    };
    if(current(twinB4Counters_)) return &*twinB4Counters_;
    if(current(twinAa81Counters_)) return &*twinAa81Counters_;
    return nullptr;
}
bool PhysicalSession::controlObservationsCurrent(bool loading) const {
    if(standalone()) return true;
    if(!primaryTwinFresh()) return false;
    const auto current=[&](uint16_t id) {
        const auto found=values_.find(id);
        return found!=values_.end() && found->second.at>twinTopologyAt_ && fresh(id).has_value();
    };
    for(const auto id:{base,motor,unit,maxForce,workout,childLock,otaState,chains,eccentric,inverse,extraMode,mountain,accessoryDisplayPercent})
        if(!current(id)) return false;
    if(fresh(accessoryDisplayPercent)==1 && (!current(chainsPercent) || !current(eccentricPercent))) return false;
    if(loading) for(const auto id:{position,offset,mountLock,voidLock,autoLoadStatus}) if(!current(id)) return false;
    return true;
}
std::optional<int64_t> PhysicalSession::decodeMotorMode(int64_t raw) const {
    if(!twinObserved_) return motorMode(raw);
    if(raw==0 || raw==pairedUnloaded) return 0;
    if(raw==1 || raw==pairedLoaded) return 1;
    if(raw==4 || raw==5 || raw==pairedAutoMode) return raw;
    return {};
}
int PhysicalSession::motorCommand(bool loaded) const {
    if(!twinObserved_) return loaded ? 5 : 4;
    // The retained controller route permits explicit unload even with missing
    // motor/readiness data. Fresh load permission is checked separately.
    const auto raw=fresh(motor);
    const bool legacy=raw==4 || raw==5 || ((!raw || (*raw!=0 && *raw!=1 && *raw!=pairedUnloaded && *raw!=pairedLoaded && *raw!=pairedAutoMode)) && pairedMotorFamily_==PairedMotorFamily::Legacy);
    return legacy ? (loaded ? 5 : 4) :
        (loaded ? pairedLoaded : pairedUnloaded);
}
std::optional<int> PhysicalSession::encodedWeight(int ticks,bool baseWeight) const {
    if(!twinObserved_) return convertWeightUnits(ticks,report_.unit,WeightUnit::Pounds);
    const auto maximum=fresh(maxForce);
    if(!primaryTwinFresh() || !maximum || *maximum<1 || *maximum>65535) return {};
    return encodeDeviceWeight(ticks,report_.unit,2,baseWeight ? 5 : 0,int(*maximum),baseWeight);
}
const char* PhysicalSession::readOnlyControlReason() const {
    return twinObserved_ ? "Use VOLTRA controls" : "Checking VOLTRA connection";
}
bool PhysicalSession::sendHello(bool preparing) {
    Bytes hello(21,0);const std::string name="VOLTRA Remote";std::copy(name.begin(),name.end(),hello.begin());
    hello.insert(hello.end(),helloIdentity_.begin(),helloIdentity_.end());hello.push_back(1);
    return send(0x4f,hello,1,0x10,0x04,preparing);
}
bool PhysicalSession::send(uint8_t command,const Bytes& payload,uint8_t sender,uint8_t receiver,uint8_t type,bool preparingHello) {
    // Before connection completion, permit only the first session hello. Normal
    // readiness and every command path still require the complete connection.
    if(!connected_ && !(preparingHello && command==0x4f && bootstrap_==0 && !accepted_ && !helloPrepared_)) return false;
    if(readOnlyProbe_) {
        // Only session authentication and documented read queries can leave a
        // discovery connection. In particular no parameter/telemetry setup,
        // workout entry, vendor load, refresh or pairing operation is allowed.
        const bool handshake=!accepted_ && ((bootstrap_==0 && command==0x4f) ||
            (bootstrap_==1 && command==0xff) || (bootstrap_==2 && command==0x27));
        const bool query=command==0x0f || (command==twinStatusCommand && payload.empty()) ||
            (command==0x74 && payload.empty()) || (command==0x77 && payload.size()==1 && payload[0]<=1) ||
            (command==0xab && payload==Bytes{1});
        if(!handshake && !query) return false;
    }
    if(!accepted_) Serial.printf("%llu VOLTRA bootstrap command %02x\n",static_cast<unsigned long long>(now_),unsigned(command));
    lastWrite_=now_;
    // All three captured bootstrap headers use sequence zero. Ordinary reads
    // and explicit control requests use the session's incrementing sequence.
    const uint16_t sequence=accepted_ ? sequence_++ : 0;
    if(transport_.write(VoltraGattProfile::write,buildFrame(command,payload,sequence,sender,receiver,type))!=TransportResult::Accepted) {
        status_="Bluetooth write failed";connectionFailure_=true;
        transport_.disconnect();return false;
    }
    if(!accepted_) bootstrapWriteJustCompleted_=true;
    return true;
}
bool PhysicalSession::read(std::initializer_list<uint16_t> ids) {
    Bytes b; append16(b,uint16_t(ids.size()));
    for(auto id:ids) append16(b,id);
    return send(0x0f,b);
}
bool PhysicalSession::standaloneForceContext() const {
    if(readOnlyProbe_ || !standalone() || fresh(workout)!=1 ||
       !report_.loadStateKnown || !report_.loaded || report_.autoLoadArmed) return false;
    const auto raw=fresh(motor),units=fresh(unit),weight=fresh(base);
    return raw && weight && (units==0 || units==1) &&
        (freshMotorMode()!=autoLoadMotorMode || fresh(autoLoadStatus)==autoLoadComplete);
}
void PhysicalSession::observeStandaloneForce(std::optional<int> tenthsLb) {
    if(tenthsLb && *tenthsLb>=0 && *tenthsLb<=maximumCableForceTenthsLb && standaloneForceContext()) {
        standaloneForce_=Observed{*tenthsLb,now_};
        traceLiveForce();
    } else standaloneForce_.reset();
}
bool PhysicalSession::writeParameter(uint16_t id,int value,int bytes) {
    if(readOnlyProbe_) return false;
    Bytes b{1,0};append16(b,id);
    for(int i=0;i<bytes;++i) b.push_back(uint8_t(uint32_t(value)>>(i*8)));
    // Numeric control trace only; no handshake identity or device address.
    Serial.printf("%llu VOLTRA write request id=%u value=%d\n",static_cast<unsigned long long>(now_),unsigned(id),value);
    diagnostic("BLE parameter write id="+std::to_string(id)+" value="+std::to_string(value));
    if(!send(0x11,b)) return false;
    waitingWrite_=std::make_pair(id,value);waitingAt_=now_;return true;
}
void PhysicalSession::notification(const std::string& uuid,const Bytes& bytes) {
    if(!connected_ || (uuid!=VoltraGattProfile::notify && uuid!=VoltraGattProfile::write && uuid!=VoltraGattProfile::telemetry)) return;
    const size_t channel=uuid==VoltraGattProfile::notify ? 0 : uuid==VoltraGattProfile::write ? 1 : 2;
    if(bleTrace_) {
        auto& route=bleTrace_->channels[channel];
        countTrace(route.notifications);
        if(accepted_ && bytes.size()>=11 && bytes[0]==wire::magic &&
           bytes[2]==0x04 && bytes[4]==0x10 && bytes[5]==0xaa && bytes[10]==0xb4 &&
           crc8(bytes.data(),3)==bytes[3]) countTrace(route.b4Headers);
    }
    if(accepted_ && channel==2 && rawTelemetryHeaders_<4 && !bytes.empty()) {
        ++rawTelemetryHeaders_;
        Serial.printf("VOLTRA telemetry transport bytes=%u marker=%02x",unsigned(bytes.size()),unsigned(bytes[0]));
        if(bytes[0]==0x55 && bytes.size()>=11) Serial.printf(" declared=%u type=%02x cmd=%02x",unsigned(bytes[1]),unsigned(bytes[2]),unsigned(bytes[10]));
        Serial.println();
    }
    // Bounded transport diagnosis only; never use unvalidated bytes as state.
    if(accepted_ && telemetryHeaders_<3 && bytes.size()>=17 && bytes[0]==0x55 && bytes[10]==0xaa && bytes[11]==0x81) {
        ++telemetryHeaders_;
        Serial.printf("VOLTRA stream header channel=%u bytes=%u declared=%u receiver=%02x protocol=%02x%02x subtype=%02x%02x\n",
            unsigned(channel),unsigned(bytes.size()),unsigned(bytes[1]),unsigned(bytes[5]),unsigned(bytes[9]),unsigned(bytes[8]),unsigned(bytes[11]),unsigned(bytes[12]));
    }
    auto& parser=parsers_[channel];
    if(now_-fragmentAt_[channel]>1000) parser.reset();
    fragmentAt_[channel]=now_;
    for(const auto& f:parser.feed(bytes)) {
        if(bleTrace_ && accepted_) traceFrame(channel,f);
        if(accepted_ && f.command==0xaa && f.payload.size()>=2 && !telemetryTypes_[f.payload[0]]) {
            telemetryTypes_[f.payload[0]]=true;
            Serial.printf("VOLTRA telemetry subtype=%02x%02x bytes=%u channel=%u receiver=%02x protocol=%04x\n",
                unsigned(f.payload[0]),unsigned(f.payload[1]),unsigned(f.payload.size()),unsigned(channel),unsigned(f.receiver),unsigned(f.protocol));
        }
        // Bounded headers only: no identity, activation key or raw payload logging.
        if(diagnosticFrames_++<24) Serial.printf("VOLTRA frame channel=%u cmd=%02x sender=%02x receiver=%02x bytes=%u\n",unsigned(channel),unsigned(f.command),unsigned(f.sender),unsigned(f.receiver),unsigned(f.payload.size()));
        // B4 uses the protocol field as its runtime-source discriminator.
        // Admit only the independently decoded full standalone versions; other
        // commands retain the ordinary VOLTRA protocol/direction boundary.
        if(f.command==0xb4) {
            const auto runtime=decodeRuntimeTarget(f);
            const auto pairedRuntime=decodeTwinRuntime(f);
            if(f.type==0x04 && f.sender==0x10 && f.receiver==0xaa && f.protocol>=0x10 && f.protocol<=0x12 && !pairedRuntime) {
                pairedMotionUsableForEdit_=false;
                clearTwinMeasuredForce();
                if(twinStairsIntent_) cancelWrites("Drop stopped: paired motion unavailable");
                clearTwinStairsBoundary();
            }
            if(accepted_ && f.receiver==0xaa) {
                ++runtimeTargetFrames_;runtimeTargetSource_=f.protocol;runtimeTargetBytes_=f.payload.size();
                runtimeTargetShapeValid_=runtime.has_value() || pairedRuntime.has_value();
            }
            // Runtime sources may share/reuse a sequence. Every complete valid
            // sample is an observation; the ordinary command-reply de-duplicate
            // key must not suppress it or a missing-target clearing sample.
            if(runtime || pairedRuntime) apply(f);
            continue;
        }
        // Observe the shape of even unrecognized Twin AA81 packets. Only a
        // fully validated frame below is allowed to supply display counters.
        if(accepted_ && twinObserved_ && f.sender==0x10 && f.receiver==0xaa &&
            f.command==0xaa && !f.payload.empty() && f.payload.front()==0x81) {
            ++twinAa81Seen_;twinAa81LastBytes_=f.payload.size();twinAa81LastProtocol_=f.protocol;
        }
        if(accepted_ && twinObserved_ && f.sender==0x10 && f.receiver==0xaa &&
           f.command==0xaa && !f.payload.empty() && f.payload.front()==0x80) {
            ++twinAa80Seen_;twinAa80LastBytes_=f.payload.size();
            twinAa80LastStatus_=f.payload.size()>=5 ? f.payload[4] : -1;
        }
        if(f.protocol!=wire::protocolId || f.receiver!=0xaa || f.sender!=0x10) continue;
        // Status, parameter pushes and vendor telemetry are observations, not ACKs.
        // Reused sequences must not hide role loss, inactive status or motion
        // that invalidates an unsent automatic edit. Logical rep/set guards
        // handle repeated observations without replaying a completed event.
        if(f.command==twinStatusCommand || f.command==0xab || f.command==0xaa || f.command==0x10) {apply(f);continue;}
        const auto key=std::make_pair(f.command,f.sequence);
        if(std::find(seen_.begin(),seen_.end(),key)!=seen_.end()) continue;
        seen_.push_back(key);if(seen_.size()>32) seen_.pop_front();
        apply(f);
    }
}
void PhysicalSession::setBleTraceEnabled(bool enabled) {
    if(enabled==bleTrace_.has_value()) return;
    if(enabled) {
        bleTrace_.emplace();
        bleTrace_->startedAt=now_;
        bleTrace_->links=connected_ ? 1 : 0;
    } else bleTrace_.reset();
}
std::string PhysicalSession::bleTraceState() const {
    const auto raw=[&](uint16_t id,bool includeAge=false) {
        const auto found=values_.find(id);
        if(found==values_.end()) return std::string("-");
        auto value=std::to_string(found->second.value);
        if(includeAge) {
            const auto age=now_>=found->second.at ? now_-found->second.at : 0;
            value+='@';value+=age>traceCountLimit ? "9999+" : std::to_string(age);
        }
        return value;
    };
    const auto role=currentTwinRole();
    const char* topology=role==CurrentTwinRole::Master ? "master" : role==CurrentTwinRole::Follower ? "follower" :
        standalone() ? "single" : "unknown";
    auto state="BLE state l="+std::to_string(bleTrace_->links)+" role="+topology+
        " base/unit/WT="+raw(base)+"/"+raw(unit)+"/"+raw(workout)+
        " IC/EO="+raw(chains)+"/"+raw(eccentric)+" pct="+raw(accessoryDisplayPercent)+
        "/"+raw(percentParameter(true))+"/"+raw(percentParameter(false))+
        " auto21272/21389/21447="+raw(autoLoadEnabled,true)+"/"+raw(autoLoadSafetyEnabled,true)+"/"+raw(autoLoadStatus,true);
    if(bleTrace_->countdownReads || bleTrace_->countdownReplies)
        state+=" C21448="+std::to_string(bleTrace_->countdownReplies)+"/"+std::to_string(bleTrace_->countdownReads);
    if(bleTrace_->rate || bleTrace_->mask)
        state+=" Hz/mask="+(bleTrace_->rate ? std::to_string(*bleTrace_->rate) : "-")+
            "/"+(bleTrace_->mask ? std::to_string(*bleTrace_->mask) : "-");
    if(bleTrace_->workoutLink==bleTrace_->links && bleTrace_->idleStartedAt)
        state+=" AA81idle="+std::to_string(bleTrace_->idleLastAt-*bleTrace_->idleStartedAt)+"ms";
    if(bleTrace_->returnMarkers)
        state+=" end/start="+std::to_string(bleTrace_->returnEndpoints)+"/"+
            std::to_string(bleTrace_->returnMarkers)+bleTrace_->returnGate;
    if(bleTrace_->forceSamples) {
        const auto span=bleTrace_->lastForceAt-bleTrace_->firstForceAt;
        const auto summary=" force="+std::to_string(bleTrace_->forceSamples)+"/"+
            std::to_string(span)+"ms gap="+std::to_string(bleTrace_->longestForceGapMs)+"ms";
        if(state.size()+summary.size()<=EventLog::maximumMessageBytes) state+=summary;
    }
    return state;
}
std::vector<std::string> PhysicalSession::bleTraceReport() const {
    if(!bleTrace_) return {};
    const auto& trace=*bleTrace_;
    std::vector<std::string> rows;
    rows.reserve(2+trace.samples.size());
    auto routes="BLE trace v1 links="+std::to_string(trace.links)+" rx/crc/B4hdr=";
    for(size_t i=0;i<trace.channels.size();++i) {
        const auto& route=trace.channels[i];
        if(i) routes+=',';
        routes+=std::to_string(route.notifications)+"/"+std::to_string(route.frames)+"/"+std::to_string(route.b4Headers);
    }
    routes+=" B4="+std::to_string(trace.b4Frames)+"@"+std::to_string(trace.b4Protocol)+"/"+std::to_string(trace.b4PayloadBytes);
    routes+=" AA80-86/94=";
    for(size_t i=0;i<trace.vendorFrames.size();++i) {
        if(i) routes+=',';
        routes+=std::to_string(trace.vendorFrames[i]);
    }
    routes+=" len81/94="+std::to_string(trace.aa81PayloadBytes)+"/"+std::to_string(trace.aa94PayloadBytes)+
        " Hz/mask="+(trace.rate ? std::to_string(*trace.rate) : "-")+"/"+(trace.mask ? std::to_string(*trace.mask) : "-");
    rows.push_back(std::move(routes));
    // A later read-only topology probe can be active when the user sends the
    // report. Keep the context of the Twin workout that produced the samples.
    const auto state=accepted_ && (!readOnlyProbe_ || !trace.workoutLink || trace.workoutLink==trace.links)
        ? bleTraceState() : trace.lastState;
    if(!state.empty()) rows.push_back(state);
    constexpr std::array<const char*,size_t(TraceSampleKind::Count)> names{
        "AA80", "AA81 pull", "AA81 return", "B4 single", "B4 twin", "B4 twin negative", "AA82 pull", "AA82 return", "AA84"};
    constexpr char hex[]="0123456789abcdef";
    for(size_t i=0;i<trace.samples.size();++i) {
        const auto& sample=trace.samples[i];
        if(!sample.command) continue;
        const auto name=i==size_t(TraceSampleKind::IdleOrProgress) && sample.bytes[0]==0x81 ? "AA81 idle" : names[i];
        auto row=std::string("BLE ")+name+" +"+std::to_string(sample.ms)+"ms l="+std::to_string(sample.link)+
            " c="+std::to_string(sample.channel)+" t="+std::to_string(sample.twin)+
            " proto/n="+std::to_string(sample.protocol)+"/"+std::to_string(sample.payloadBytes);
        size_t byte=0;
        for(const auto& window:sample.windows) {
            if(!window.size) break;
            row+=" "+std::to_string(window.offset)+"=";
            for(size_t j=0;j<window.size;++j,++byte) {
                row+=hex[sample.bytes[byte]>>4];row+=hex[sample.bytes[byte]&0x0f];
            }
        }
        rows.push_back(std::move(row));
    }
    return rows;
}
void PhysicalSession::traceSample(TraceSampleKind kind,size_t channel,const Frame& f,
                                  std::initializer_list<TraceWindow> windows) {
    // Keep the recent workout samples if discovery reconnects only to read
    // topology. Route and packet counters still include those connections.
    if(readOnlyProbe_ && bleTrace_->workoutLink && bleTrace_->workoutLink!=bleTrace_->links) return;
    auto& sample=bleTrace_->samples[size_t(kind)];
    sample={};
    sample.ms=uint32_t(std::min<uint64_t>(now_-bleTrace_->startedAt,UINT32_MAX));
    sample.link=bleTrace_->links;
    sample.channel=uint8_t(channel);
    sample.command=f.command;
    sample.protocol=f.protocol;
    sample.payloadBytes=uint16_t(f.payload.size());
    sample.twin=twinObserved_;
    size_t copied=0, windowIndex=0;
    for(const auto& window:windows) {
        if(windowIndex==sample.windows.size() || copied+window.size>sample.bytes.size() ||
           size_t(window.offset)+window.size>f.payload.size()) break;
        sample.windows[windowIndex++]=window;
        std::copy_n(f.payload.begin()+window.offset,window.size,sample.bytes.begin()+copied);
        copied+=window.size;
    }
}
void PhysicalSession::traceFrame(size_t channel,const Frame& f) {
    auto& trace=*bleTrace_;
    countTrace(trace.channels[channel].frames);
    // Only addressed CRC-valid fitness notifications can contribute raw bytes.
    // No complete wire header, identity, handshake, control command, or opaque
    // payload from a new firmware layout is copied into the report.
    if(f.type!=0x04 || f.sender!=0x10 || f.receiver!=0xaa) return;
    const auto& p=f.payload;
    if(f.command==0xb4) {
        countTrace(trace.b4Frames);
        trace.b4Protocol=f.protocol;
        trace.b4PayloadBytes=uint16_t(p.size());
        if(const auto twin=decodeTwinRuntime(f)) {
            const auto kind=twin->localVelocityMmPerSecond<0 ? TraceSampleKind::TwinB4Negative : TraceSampleKind::TwinB4;
            if(twin->localVelocityMmPerSecond!=0 || !trace.samples[size_t(kind)].command)
                traceSample(kind,channel,f,{{0,uint8_t(p.size())}});
        } else if(decodeRuntimeTarget(f)) {
            traceSample(TraceSampleKind::SingleB4,channel,f,{{0,uint8_t(p.size())}});
        }
        return;
    }
    if(f.command!=0xaa || p.empty()) return;
    if(p[0]>=0x80 && p[0]<=0x86) countTrace(trace.vendorFrames[p[0]-0x80]);
    if(p[0]==0x81) trace.aa81PayloadBytes=uint16_t(p.size());
    if(p[0]==0x94) {
        countTrace(trace.vendorFrames.back());
        trace.aa94PayloadBytes=uint16_t(p.size());
    }
    if(f.protocol!=wire::protocolId) return;
    if(const auto counters=decodeExtendedTwinCounters(f)) {
        // Exact Steven 81/42 layout. Byte windows are the phase/counters,
        // both motion triplets from Albert and the unverified final word.
        const bool samplingMovement=counters->phase==1 || counters->phase==3;
        if(!readOnlyProbe_ && primaryTwinFresh()) {
            if(samplingMovement) trace.workoutLink=trace.links;
            if(trace.workoutLink==trace.links) {
                if(counters->phase!=0) trace.idleStartedAt.reset();
                else {
                    if(!trace.idleStartedAt || now_<trace.idleLastAt || now_-trace.idleLastAt>motionFreshMs)
                        trace.idleStartedAt=now_;
                    trace.idleLastAt=now_;
                }
            }
        }
        if(samplingMovement) {
            traceSample(counters->phase==1 ? TraceSampleKind::Pull : TraceSampleKind::Return,
                        channel,f,{{0,6},{11,6},{46,6},{66,2}});
        }
    } else if(p.size()==45 && p[0]==0x81 && p[1]==0x2b && !readOnlyProbe_ && standalone() &&
              report_.loadStateKnown && report_.loaded && !report_.autoLoadArmed) {
        if(p[2]==1 || p[2]==3) {
            if(trace.workoutLink!=trace.links) trace.idleStartedAt.reset();
            trace.workoutLink=trace.links;
            traceSample(p[2]==1 ? TraceSampleKind::Pull : TraceSampleKind::Return,channel,f,{{0,6},{11,6}});
        } else if(p[2]==0 && motionAt_ && motionPhase_!=0) {
            traceSample(TraceSampleKind::IdleOrProgress,channel,f,{{0,6},{11,6}});
        }
    } else if(p.size()==39 && p[0]==0x80 && p[1]==0x25 && p[2]==1 && p[3]==0 && p[4]<=4) {
        traceSample(TraceSampleKind::Workout,channel,f,{{0,5}});
    } else if(p.size()==61 && p[0]==0x82 && p[1]==0x3b && (p[2]==1 || p[2]==2)) {
        // HJewkes c76a523 exact per-rep descriptor and numeric fields.
        const auto kind=p[2]==1 ? TraceSampleKind::RepPull : TraceSampleKind::RepReturn;
        traceSample(kind,channel,f,{{0,10}});
    } else if(p.size()==66 && p[0]==0x84 && p[1]==0x40 && twinObserved_) {
        // HJewkes c76a523 config calls the word at 38 pull-volume, while
        // a53804e read it as target. Record the bytes without interpretation.
        traceSample(TraceSampleKind::IdleOrProgress,channel,f,{{0,2},{38,4}});
    }
}
void PhysicalSession::traceLiveForce() {
    if(!bleTrace_) return;
    auto& trace=*bleTrace_;
    if(!trace.forceSamples || trace.forceLink!=trace.links || now_<trace.lastForceAt) {
        trace.forceLink=trace.links;
        trace.firstForceAt=now_;
        trace.forceSamples=0;
        trace.longestForceGapMs=0;
    } else {
        const auto gap=uint32_t(std::min<uint64_t>(now_-trace.lastForceAt,UINT32_MAX));
        trace.longestForceGapMs=std::max(trace.longestForceGapMs,gap);
    }
    trace.lastForceAt=now_;
    countTrace(trace.forceSamples);
}
void PhysicalSession::traceReturnBoundary(bool endpoint) {
    if(!bleTrace_ || readOnlyProbe_ || !standalone()) return;
    auto& trace=*bleTrace_;
    countTrace(endpoint ? trace.returnEndpoints : trace.returnMarkers);
    const auto show=[](std::optional<int64_t> value) {return value ? std::to_string(*value) : "-";};
    trace.returnGate=" gate="+std::to_string(liveWeightReady())+" m/d/mt/v="+show(freshMotorMode())+
        "/"+show(freshDirectMotorMode())+"/"+show(fresh(mountLock))+"/"+show(fresh(voidLock));
}
void PhysicalSession::apply(const Frame& f) {
    const auto& p=f.payload;
    if(f.command==0x27 && p.size()==3 && p[0]==0x82 && p[1]==1) {
        accepted_=p[2]==0;
        status_=accepted_ ? "Reading VOLTRA state" : "VOLTRA refused connection";
        diagnostic("Session acceptance="+std::to_string(p[2]));
        Serial.printf("VOLTRA acceptance %u\n",unsigned(p[2]));
        if(!accepted_) {connectionFailure_=true;transport_.disconnect();}
        return;
    }
    if(!accepted_) return;
    if(f.command==0xb4) {
        if(const auto sample=decodeTwinRuntime(f)) {
            observeTwinMeasuredForce(sample->localForceTenthsLb,sample->peerForceTenthsLb);
            if(twinRepPhase_ && twinRepPhase_->value==0 &&
               (sample->localVelocityMmPerSecond>stationarySpeedMmPerSec ||
                sample->peerVelocityMmPerSecond>stationarySpeedMmPerSec)) twinReturnForce_.reset();
            const bool usable=sample->localForceTenthsLb<=maximumCableForceTenthsLb &&
                sample->peerForceTenthsLb<=maximumCableForceTenthsLb &&
                sample->localForceTenthsLb+sample->peerForceTenthsLb<=maximumCableForceTenthsLb &&
                sample->localPositionMm!=0xffff && sample->peerPositionMm!=0xffff;
            if(!usable) {
                if(twinStairsIntent_) cancelWrites("Drop stopped: paired motion unavailable");
                clearTwinStairsBoundary();
            } else if(twinStairsWindow_ || twinStairsIntent_) {
                const auto& anchor=twinStairsIntent_ ? *twinStairsIntent_ : *twinStairsWindow_;
                if((sample->setCount && sample->repCount &&
                    (*sample->setCount!=anchor.count.set || *sample->repCount!=anchor.count.rep)) ||
                   std::abs(sample->localVelocityMmPerSecond)>stationarySpeedMmPerSec ||
                   std::abs(sample->peerVelocityMmPerSecond)>stationarySpeedMmPerSec ||
                   std::abs(sample->localPositionMm-anchor.position)>automaticWindowDriftMm ||
                   std::abs(sample->peerPositionMm-anchor.peerPosition)>automaticWindowDriftMm) {
                    if(twinStairsIntent_) cancelWrites("Drop stopped: movement resumed");
                    twinStairsWindow_.reset();
                }
            }
            if(primaryTwinFresh()) {
                pairedMotion_=true;motionAt_=now_;++motionRevision_;
                motionPosition_=sample->localPositionMm;motionVelocity_=sample->localVelocityMmPerSecond;
                peerMotionVelocity_=sample->peerVelocityMmPerSecond;motionForce_=sample->localForceTenthsLb;
                if(std::abs(motionVelocity_)>stationarySpeedMmPerSec ||
                   std::abs(peerMotionVelocity_)>stationarySpeedMmPerSec) twinIdleSince_.reset();
                // These extreme unproven words remain raw telemetry, but may
                // not authorize an already-loaded base edit. Signed velocity
                // -1 is legitimate and is not treated as a missing channel.
                pairedMotionUsableForEdit_=sample->localForceTenthsLb!=0xffff && sample->peerForceTenthsLb!=0xffff &&
                    sample->localPositionMm!=0xffff && sample->peerPositionMm!=0xffff;
                if(sample->setCount && sample->repCount) {
                    ++twinB4CounterFrames_;
                    telemetryAt_=now_;deviceSet_=*sample->setCount;deviceRep_=*sample->repCount;
                }
                // B4 counts have no phase/completion discriminator. They must
                // not renew completed-rep events or trigger Stairs/RP drops.
                updateReport();
                if(sample->setCount && sample->repCount && twinCounterContext())
                    twinB4Counters_=TimedTwinCounters{{*sample->setCount,*sample->repCount},now_};
            }
            return;
        }
        const auto decoded=decodeRuntimeTarget(f);
        if(!decoded) return;
        observeStandaloneForce(decoded->forceTenthsLb);
        updateReport();return;
    }
    if(f.command==twinStatusCommand) {
        const auto decoded=decodeTwinStatus(f);
        const bool previousAccepted=twinReplyAccepted_,previousSeen=twinReplySeen_;
        const bool previousFresh=twinStatusFresh();
        // Pushes, replies and validity changes share one log budget.
        constexpr uint64_t twinLogIntervalMs=30000;
        const bool logDue=!previousSeen || now_<twinDiagnosticAt_ || now_-twinDiagnosticAt_>=twinLogIntervalMs;
        twinReplySeen_=true;
        twinReplyBytes_=p.size();
        twinReplyDiagnostic_=twinStatusDiagnostic(f,selectedAddress_);
        twinReplyOwnMatch_=decoded && selectedAddress_ && decoded->own==*selectedAddress_;
        twinReplyAccepted_=decoded && twinReplyOwnMatch_;
        if(primaryPeer_ && decoded && (!twinReplyOwnMatch_ || decoded->state==twinStatusAlone ||
           decoded->role==TwinStatusRole::Follower || decoded->peer!=*primaryPeer_))
            invalidatePrimaryRoute("VOLTRA pair changed; reconnect");
        // A fully decoded non-alone indication contradicts standalone safety
        // even when its identity cannot be trusted. Quarantine controls without
        // accepting that identity, topology or combined readback scope.
        if(decoded && decoded->state!=twinStatusAlone) {
            if(!twinObserved_ && !twinReplyOwnMatch_)
                diagnostic("Twin indication quarantined state="+std::to_string(decoded->state)+" ownMatch=0");
            twinObserved_=true;
        }
        if(twinReplyAccepted_) {
            const bool scopeChanged=!twinStatus_ || decoded->state!=twinStatus_->state ||
                decoded->rawState!=twinStatus_->rawState || decoded->marker!=twinStatus_->marker || decoded->peer!=twinStatus_->peer;
            const bool changed=!previousFresh || !twinStatus_ || decoded->state!=twinStatus_->state ||
                decoded->rawState!=twinStatus_->rawState || decoded->marker!=twinStatus_->marker ||
                decoded->peer!=twinStatus_->peer;
            if(changed) {
                twinTopologyAt_=now_;
                directIdle_.reset();directWorkout_.reset();
                if(scopeChanged && standaloneTrainingSeen_ && !standaloneTwinJoinedAt_ &&
                   decoded->state==twinStatusPaired && decoded->role!=TwinStatusRole::Unknown)
                    standaloneTwinJoinedAt_=now_;
                standaloneForce_.reset();
                clearRepBoundary();automaticWeightWindow_.reset();
                singleAutoFollowup_=SingleAutoFollowup::None;
                motionAt_=0;pairedMotion_=pairedMotionUsableForEdit_=false;
                if(busy() && !unloading()) cancelWrites("Waiting for VOLTRA connection state");
                if(scopeChanged) {
                    clearTwinDisplayTelemetry();
                    twinAa81Tails_={};
                    deviceSet_.reset();deviceRep_.reset();telemetryAt_=repAt_=0;
                    completedRep_=0;repSet_.reset();boundarySet_.reset();completedSets_.reset();completedReps_.reset();
                    workoutStatus_.reset();closedSet_.reset();setEndedAt_=setEndRevision_=0;
                }
            }
            twinStatus_=decoded;twinStatusAt_=now_;
            if(!primaryRouteRevoked_ && decoded->state==twinStatusPaired && decoded->role==TwinStatusRole::Master)
                primaryPeer_=decoded->peer;
            if((changed || !previousAccepted) && logDue) {
                diagnostic("Twin status="+std::to_string(decoded->state)+" "+twinReplyDiagnostic_);
                twinDiagnosticAt_=now_;
            }
        } else {
            // Invalid or wrong-device topology invalidates the previous live
            // proof without erasing the connection's detected-Twin latch.
            twinStatus_.reset();
            clearTwinDisplayTelemetry();
            twinAa81Tails_={};
            directIdle_.reset();directWorkout_.reset();
            standaloneForce_.reset();
            clearRepBoundary();
            if(automaticWeightWindow_) cancelWrites("Drop stopped: device changed");
            singleAutoFollowup_=SingleAutoFollowup::None;
            // Alternating 22-byte pushes and 23-byte replies must not erase
            // every useful event with the same rejection. The latest detail
            // remains in every report, even between these bounded log entries.
            if(logDue) {
                diagnostic("Twin status rejected "+twinReplyDiagnostic_);
                twinDiagnosticAt_=now_;
            }
        }
        updateReport();return;
    }
    if(f.command==0xaa) {applyTelemetry(f);return;}
    if(f.command==0xab) {
        // Errors/truncated payloads supply no replacement activation fact.
        // A valid status with an unknown flag is a current contradiction and
        // fails closed. The outer envelope/source/CRC guards still apply.
        if(p.size()<2 || p[0]!=0) return;
        const bool known=p[1]==0 || p[1]==1;
        const bool active=known && p[1]==1;
        if(activationKnown_!=known || activated_!=active)
            diagnostic(std::string("VOLTRA activation status ")+(known ? active ? "active" : "inactive" : "unknown"));
        activationKnown_=known;activated_=active;activationStatusAt_=now_;
        return;
    }
    if(f.command==0x77 && diagnosticVersions_++<2) {
        // These are module/product identifiers, not the installed app release.
        // EP1.0 is also present on the user's 2.x machine. Never use it to select
        // a 1.x resistance limit. Log only bounded known module/version tokens.
        std::string text(p.begin(),p.end());
        for(const std::string prefix:{"EP","BP","MainControlv","MotorControl","BMS","PMU"}) {
            for(size_t at=0;(at=text.find(prefix,at))!=std::string::npos;++at) {
                size_t end=at+prefix.size();
                while(end<text.size() && end-at<32 && ((text[end]>='0' && text[end]<='9') || text[end]=='.')) ++end;
                const auto token=text.substr(at,end-at);
                if(end>at+prefix.size() && token.find('.')!=std::string::npos)
                    Serial.printf("VOLTRA module tag %s (not app firmware)\n",token.c_str());
            }
        }
    }
    if(f.command!=0x0f && f.command!=0x10) return;
    size_t at=f.command==0x0f ? 1 : 0;
    if(p.size()<at+2 || (f.command==0x0f && p[0]!=0)) return;
    const auto count=u16(p,at);at+=2;if(count>32) return;
    std::map<uint16_t,int64_t> decoded;
    for(unsigned n=0;n<count;++n) {
        if(at+2>p.size()) return; const auto id=u16(p,at);at+=2;
        const int bytes=width(id);
        if(!bytes || at+bytes>p.size()) { diagnostic("Unparsed parameter="+std::to_string(id)+" bytes="+std::to_string(p.size()));Serial.printf("VOLTRA unparsed parameter %u\n",unsigned(id));return; }
        uint64_t value=0;for(int i=0;i<bytes;++i) value|=uint64_t(p[at++])<<(8*i);
        // Only retain presence for a paired identifier; do not log/persist it.
        decoded[id]=id==pairedDevice ? int64_t(value!=0) :
            (id==chainsPercent || id==eccentricPercent) ? int32_t(value) :
            (id==eccentric || id==liveWireWeight) ? int16_t(value) : int64_t(value);
    }
    if(at!=p.size()) return;
    decoded.erase(motorTarget);
    decoded.erase(coworkerForceSum);
    if(decoded.empty()) return;
    if(f.command==0x0f) {
        pairedReadSupported_=pairedReadSupported_ || decoded.count(pairedDevice)!=0;
        autoUnloadReadSupported_=autoUnloadReadSupported_ || decoded.count(autoUnloadHoldTime)!=0;
        autoLoadCountdownSupported_=autoLoadCountdownSupported_ || decoded.count(autoLoadCountdown)!=0;
    }
    bool acknowledgedMagic=false,acknowledgedEccentric=false,motorObserved=false;
    for(const auto& pair:decoded) {
        if(bleTrace_ && f.command==0x0f) {
            if(pair.first==telemetryRate) bleTrace_->rate=pair.second;
            if(pair.first==telemetrySubscribe) bleTrace_->mask=pair.second;
        }
        if(pair.first==motor) {
            if(f.command==0x0f) directMotor_=Observed{pair.second,now_};
            // Ignore only the documented stale loaded-idle echo; genuine
            // single-field changes, unloads and unknown states still invalidate.
            else if(!twinObserved_ && count>1 && motorMode(pair.second)==1 && freshDirectMotorMode()==5) continue;
            motorObserved=true;
        }
        if(pair.first==voidLock || pair.first==mountLock || pair.first==twin || pair.first==remoteCoworker ||
           pair.first==pairedDevice || pair.first==motor || pair.first==autoLoadStatus || pair.first==base) {
            const auto previous=values_.find(pair.first);
            if(previous==values_.end() || previous->second.value!=pair.second)
                diagnostic("State "+std::to_string(pair.first)+"="+std::to_string(pair.second));
        }
        const auto previous=values_.find(pair.first);
        const bool changed=previous==values_.end() || previous->second.value!=pair.second;
        if(twinObserved_ && !readOnlyProbe_ && pair.first==autoLoadStatus) {
            if(pair.second!=autoLoadCountdownPhase) {
                twinCountdownPhaseAt_.reset();twinCountdownProbes_=0;
            } else if(primaryTwinFresh() && (!twinCountdownPhaseAt_ || *twinCountdownPhaseAt_<=twinTopologyAt_ ||
                       changed || now_<previous->second.at || now_-previous->second.at>stateFreshMs)) {
                // Establish a countdown epoch. Repeated status 12 polls must not
                // immediately invalidate an adjacent direct countdown reply.
                twinCountdownPhaseAt_=now_;twinCountdownProbes_=0;
            }
        }
        if(bleTrace_ && twinCountdownPhaseAt_ && pair.first==autoLoadCountdown &&
           f.command==0x0f && pair.second>=0 && pair.second<=autoLoadCountdownMaximumMs)
            countTrace(bleTrace_->countdownReplies);
        if(pair.first==mountLock) {
            if(pair.second!=releasedMount) mountReleasedAt_.reset();
            else if(fresh(mountLock)==securedMount && (standalone() ||
                (primaryTwinFresh() && previous!=values_.end() && previous->second.at>twinTopologyAt_))) {
                // The validated parameter frame belongs to the selected unit.
                // For Twin, require the same live own-matched primary epoch.
                mountReleasedAt_=now_;
            }
        }
        const bool controlContext=pair.first==base || pair.first==unit || pair.first==motor || pair.first==workout ||
            pair.first==autoLoadStatus || pair.first==chains || pair.first==eccentric || pair.first==chainsPercent ||
            pair.first==eccentricPercent || pair.first==inverse || pair.first==mountain || pair.first==extraMode ||
            pair.first==accessoryDisplayPercent || pair.first==mountLock || pair.first==voidLock || pair.first==childLock ||
            pair.first==otaState || pair.first==maxForce || pair.first==twin || pair.first==remoteCoworker || pair.first==pairedDevice;
        if(changed && controlContext) {
            if(twinStairsIntent_) cancelWrites("Drop stopped: device changed");
            if(twinObserved_) {
                clearTwinStairsBoundary();
                const bool dropBase=pair.first==base && waitingWrite_ &&
                    waitingWrite_->first==base && waitingWrite_->second==pair.second;
                if(twinStairsDispatched_ && twinReturnForce_ && twinRepPhase_ && twinRepPhase_->value==0 &&
                   (dropBase || pair.first==chains || pair.first==eccentric)) {
                    // A drop follows the return. Its base and derived amounts
                    // don't change the measurement displayed at that return.
                    twinMeasuredForce_.reset();
                    if(dropBase) twinReturnForce_->context.base=pair.second;
                } else clearTwinMeasuredForce();
            }
            clearRepBoundary();
            if(automaticWeightWindow_) cancelWrites("Drop stopped: device changed");
        }
        if(changed && (pair.first==base || pair.first==unit || pair.first==motor || pair.first==workout ||
           pair.first==autoLoadStatus || pair.first==twin || pair.first==remoteCoworker || pair.first==pairedDevice ||
           pair.first==chains || pair.first==eccentric || pair.first==chainsPercent || pair.first==eccentricPercent ||
           pair.first==inverse || pair.first==mountain || pair.first==extraMode || pair.first==accessoryDisplayPercent))
            standaloneForce_.reset();
        values_[pair.first]={pair.second,now_};
        if(pair.first==motor && primaryRouteKnown()) {
            if(pair.second==0 || pair.second==1 || pair.second==pairedUnloaded || pair.second==pairedLoaded || pair.second==pairedAutoMode)
                pairedMotorFamily_=PairedMotorFamily::Native;
            else if(pair.second==4 || pair.second==5) pairedMotorFamily_=PairedMotorFamily::Legacy;
        }
        if((pair.first==twin || pair.first==remoteCoworker || pair.first==pairedDevice) && pair.second!=0) {
            twinObserved_=true;
            clearRepBoundary();
            if(automaticWeightWindow_) cancelWrites("Drop stopped: device changed");
            singleAutoFollowup_=SingleAutoFollowup::None;
        }
        // Only normalized parameter values; never serial numbers or BLE identities.
        if(changed && pair.first==pairedDevice) Serial.printf("VOLTRA paired endpoint present = %u\n",unsigned(pair.second!=0));
        else if(changed) Serial.printf("VOLTRA param %u = %lld\n",unsigned(pair.first),static_cast<long long>(pair.second));
        if(pair.first!=motor && waitingWrite_ && waitingWrite_->first==pair.first && now_>=waitingAt_ &&
           f.command==0x0f && now_-waitingAt_>=settingsSettleMs) {
            if(pair.second==waitingWrite_->second) {
                diagnostic("Device readback id="+std::to_string(pair.first)+" value="+std::to_string(pair.second)+
                    " source="+(f.command==0x0f ? std::string("read") : std::string("push")));
                if(pair.first==accessoryDisplayPercent) unitSwitchAt_=now_;
                acknowledgedMagic=acknowledgedMagic || pair.first==chains || pair.first==percentParameter(true);
                acknowledgedEccentric=acknowledgedEccentric || pair.first==eccentric || pair.first==percentParameter(false);
                waitingWrite_.reset();
            }
        }
    }
    if(twinStatus_ && (decoded.count(twin) || decoded.count(remoteCoworker) || decoded.count(pairedDevice))) {
        // Newly positive relationship evidence contradicts A7's alone state.
        const bool positiveRelationship=(decoded.count(twin) && decoded.at(twin)!=0) ||
            (decoded.count(remoteCoworker) && decoded.at(remoteCoworker)!=0) ||
            (decoded.count(pairedDevice) && decoded.at(pairedDevice)!=0);
        // Current paired A7 is authoritative. Optional coworker registers can
        // remain zero on a primary or be unsupported, so those defaults cannot
        // revoke its route. Positive relationship evidence still quarantines
        // an apparent standalone endpoint.
        if(twinStatus_->state==twinStatusAlone && positiveRelationship) {
            invalidatePrimaryRoute("VOLTRA pair changed; reconnect");
            twinStatus_.reset();twinReplyAccepted_=false;twinTopologyAt_=now_;
            diagnostic("Twin topology quarantined: newer relationship state");
        }
    }
    if(f.command==0x0f && decoded.count(idleToRestDuration) && twinIdleSettingRequest_) {
        const auto request=*twinIdleSettingRequest_;
        const auto seconds=decoded.at(idleToRestDuration);
        if(request.epoch==twinTopologyAt_ && now_>=request.at && now_-request.at<=writeConfirmationMs &&
           twinPresentationContext() && seconds>=3 && seconds<=15)
            twinIdleSetting_=Observed{seconds,now_};
        twinIdleSettingRequest_.reset();
    }
    // Evaluate motor confirmation after the whole response: the map visits
    // motor before Auto Load status. Report 5a65d590 showed motor 0 arriving
    // while cached status 14 still described the preceding loaded sequence.
    // Unload completes only on a direct response containing BOTH reset values;
    // never combine a motor push/read with an older cached status (even 0).
    if(directIdle_ && (fresh(motor)!=directIdle_->value || fresh(autoLoadStatus)!=0)) directIdle_.reset();
    if(directWorkout_ && (fresh(workout)!=directWorkout_->value || freshDirectMotorMode()!=freshMotorMode()))
        directWorkout_.reset();
    if(f.command==0x0f && motorObserved && decoded.count(workout)) directWorkout_=Observed{decoded.at(workout),now_};
    if(f.command==0x0f && motorObserved && decoded.count(autoLoadStatus) && decoded.at(autoLoadStatus)==0) {
        const auto raw=decoded.at(motor);
        if(raw==0 || raw==4 || raw==pairedUnloaded) directIdle_=Observed{raw,now_};
    }
    if(f.command==0x0f && primaryTwinFresh() && now_>twinTopologyAt_ && motorObserved &&
       decoded.count(autoLoadStatus) && decoded.at(autoLoadStatus)==0) {
        const auto mode=decodeMotorMode(decoded.at(motor));
        // Freshness gaps and unloaded pushes cannot re-arm priority work.
        if(mode==0 || mode==4) pairedDirectRefreshSent_=false;
    }
    if(waitingWrite_ && waitingWrite_->first==motor && now_>=waitingAt_ && motorObserved) {
        const auto observed=decodeMotorMode(decoded.at(motor));
        const auto autoState=fresh(autoLoadStatus);
        const bool unloaded=(waitingWrite_->second==4 || waitingWrite_->second==pairedUnloaded) && f.command==0x0f && (observed==0 || observed==4) &&
            decoded.count(autoLoadStatus) && decoded.at(autoLoadStatus)==0;
        const bool loaded=(waitingWrite_->second==5 || waitingWrite_->second==pairedLoaded) && (observed==1 || observed==5);
        const int autoMode=twinObserved_ ? pairedAutoMode : autoLoadMotorMode;
        const int autoComplete=twinObserved_ ? pairedAutoComplete : autoLoadComplete;
        const bool autoArmed=(waitingWrite_->second==38 || waitingWrite_->second==pairedAutoMode) && (observed==38 ||
            (observed==autoMode && autoState && *autoState>=autoLoadWaiting && *autoState<=autoComplete));
        if(unloaded || loaded || autoArmed) {
            diagnostic("Device readback id="+std::to_string(motor)+" value="+std::to_string(decoded.at(motor))+
                " source="+(f.command==0x0f ? std::string("read") : std::string("push"))+
                (unloaded ? " Auto Load status=0" : ""));
            waitingWrite_.reset();
        }
    }
    updateReport();
    if(liveBefore_) {
        if(acknowledgedMagic) liveBefore_->magic=report_.settings.magic;
        if(acknowledgedEccentric) liveBefore_->eccentric=report_.settings.eccentric;
    }
}
void PhysicalSession::applyTelemetry(const Frame& f) {
    const auto& p=f.payload;
    // Paired B4 is separately decoded. Standalone phase/completed-rep words
    // must not manufacture paired completion or automatic drop events.
    if(twinObserved_) {
        const bool displayContext=twinPresentationContext() && now_>twinTopologyAt_;
        if(!displayContext) twinIdleSince_.reset();
        if(const auto counters=decodeExtendedTwinCounters(f)) {
            // Albert c4f2884 voltra_protocol.cpp:285-299 maps this exact
            // extended layout's local/peer motion blocks to measured 0.1 LB.
            // Frame runtime offsets9/44 become payload offsets11/46 after
            // the81/42 prefix; no tail/target word is used as cable force.
            observeTwinMeasuredForce(u16(p,11),u16(p,46));
            observeTwinStairsMotion(f);
            ++twinAa81Decoded_;
            if(displayContext) {
                const TwinDisplayCounters count{counters->set,counters->rep};
                if(!twinWorkoutPhase_ || twinWorkoutPhase_==TwinWorkoutPhase::InProgress) {
                    observeTwinReturnForce(count,counters->phase,p);
                    const bool motionFresh=pairedMotion_ && motionAt_ && now_>=motionAt_ &&
                        now_-motionAt_<=motionFreshMs;
                    const bool moving=motionFresh && (std::abs(motionVelocity_)>stationarySpeedMmPerSec ||
                        std::abs(peerMotionVelocity_)>stationarySpeedMmPerSec);
                    if(counters->phase!=0 || moving) twinIdleSince_.reset();
                    else if(!twinIdleSince_ || !twinRepPhase_ || now_<twinRepPhase_->at ||
                            now_-twinRepPhase_->at>motionFreshMs) twinIdleSince_=now_;
                    twinRepPhase_=Observed{counters->phase,now_};
                    if(counters->phase==1 || counters->phase==3) twinAutoFirstRepPending_=false;
                }
                twinAa81Counters_=TimedTwinCounters{count,now_};
                // Albert c4f2884 notes an optional two-byte Twin trailer.
                // The exact 68-byte Steven profile is validated above, but
                // its last word is not confirmed as a target or in any unit.
                if(counters->phase==1 || counters->phase==3)
                    twinAa81Tails_[counters->phase==1?0:1]=TwinAa81Tail{counters->set,counters->rep,u16(p,66),now_};
            }
        } else if(f.type==0x04 && p.size()==39 &&
                  p[0]==0x80 && p[1]==0x25 && p[2]==1 && p[3]==0) {
            // Steven 1c14860 documents workout status in the same flow that
            // recognizes paired 81/42 reps. Require our exact Weight Training
            // shape. Status 2 can precede the first rep. Keep it out of the
            // standalone control, drop and rest logic.
            const auto phase=p[4]<=uint8_t(TwinWorkoutPhase::Unloading)
                ? std::optional<TwinWorkoutPhase>(static_cast<TwinWorkoutPhase>(p[4])) : std::nullopt;
            if(phase==TwinWorkoutPhase::Unloaded || phase==TwinWorkoutPhase::Unloading ||
               (displayContext && phase==TwinWorkoutPhase::Resting)) clearTwinMeasuredForce();
            if(phase) ++twinAa80Decoded_;
            if(displayContext) {
                if(phase!=TwinWorkoutPhase::InProgress || (twinWorkoutPhase_ && phase!=twinWorkoutPhase_)) {
                    twinRepPhase_.reset();
                    twinIdleSince_.reset();
                }
                if(phase!=twinWorkoutPhase_) diagnostic("Twin workout status="+std::to_string(p[4]));
                twinWorkoutPhase_=phase;
                if(phase!=TwinWorkoutPhase::InProgress) {
                    if(twinStairsIntent_) cancelWrites("Drop stopped: set ended");
                    clearTwinStairsBoundary();
                }
                if(phase==TwinWorkoutPhase::Unloaded || phase==TwinWorkoutPhase::Resting ||
                   phase==TwinWorkoutPhase::Unloading) twinAutoFirstRepPending_=false;
            }
        } else if(p.size()==61 && p[0]==0x82 && p[1]==0x3b) {
            observeTwinStairsReturn(f);
        } else if(!p.empty() && p[0]==0x81) {
            if(twinStairsIntent_) cancelWrites("Drop stopped: paired motion unavailable");
            clearTwinStairsBoundary();
            clearTwinMeasuredForce();twinIdleSince_.reset();
        }
        return;
    }
    // SDK 79f6c55's on-device validated AA subtypes. Per-rep means are NOT
    // stationary-cable telemetry. No locally invented rep/set/rest counters.
    if(p.size()==61 && p[0]==0x82 && p[1]==0x3b) {
        if(p[2]!=1 && p[2]!=2) {
            clearRepBoundary();
            if(automaticWeightWindow_) cancelWrites("Drop stopped: motion unavailable");
            updateReport();return;
        }
        if(automaticWeightWindow_) cancelWrites("Drop stopped: movement resumed");
        if(p[2]==1) clearRepBoundary();
        else completedRepWindow_=false;
        if(p[2]==1) {
            deviceSet_=u16(p,4);deviceRep_=u16(p,6);telemetryAt_=now_;
            if(report_.loadStateKnown && report_.loaded && !report_.autoLoadArmed && standalone())
                lastPullMarker_=PullMarker{*deviceSet_,uint32_t(*deviceRep_)};
        }
        // SDK 79f6c55 explicitly labels these pull START / return START.
        // Retain the device's counter as a candidate only. A separate fresh
        // AA81 return-to-idle transition must finish it before Stairs can act.
        if(p[2]==2) {
            const int set=u16(p,4);const auto rep=u16(p,6);
            traceReturnBoundary(false);
            boundarySet_=set;
            const auto m=fresh(motor),u=fresh(unit),w=fresh(base);
            if(report_.loadStateKnown && report_.loaded && !report_.autoLoadArmed && standalone() && m && u && w &&
               (!workoutStatus_ || *workoutStatus_==2) && !(repSet_==set && completedRep_==rep) &&
               (!pendingReturn_ || pendingReturn_->set!=set || pendingReturn_->rep!=rep)) {
                completedRepWindow_=false;
                const bool settling=retractingReturn_ && retractingReturn_->set==set && retractingReturn_->rep==rep &&
                    now_>=retractingReturn_->idleAt && now_-retractingReturn_->idleAt<=motionFreshMs &&
                    motionVelocity_<-stationarySpeedMmPerSec;
                const bool returning=motionAt_ && now_>=motionAt_ && now_-motionAt_<=motionFreshMs &&
                    (motionPhase_==3 || settling) && deviceSet_==set && deviceRep_==rep;
                const bool adjacentPull=lastPullMarker_ && lastPullMarker_->set==set &&
                    lastPullMarker_->rep+1==rep;
                pendingReturn_=ReturnBoundary{set,rep,returning,adjacentPull,*m,*u,*w};
            }
            lastPullMarker_.reset();
        }
    } else if(p.size()==127 && p[0]==0x86 && p[1]==0x7d) {
        clearRepBoundary();
        if(automaticWeightWindow_) cancelWrites("Drop stopped: set ended");
        completedSets_=u16(p,3);completedReps_=u16(p,5);telemetryAt_=now_;
        Serial.printf("VOLTRA workout summary sets=%d reps=%d\n",*completedSets_,*completedReps_);
    } else if(p.size()==97 && p[0]==0x85 && p[1]==0x5f) {
        clearRepBoundary();
        if(automaticWeightWindow_) cancelWrites("Drop stopped: set ended");
        // SDK 79f6c55: set-close report after the final rep. Its decoded schema
        // has no set index; retain the index actually observed in this session.
        completedSets_=boundarySet_ ? boundarySet_ : deviceSet_;
        completedReps_=u16(p,15);telemetryAt_=now_;
        // A repeated close/summary for this set must not restart the rest clock.
        if(completedSets_ && *completedReps_>0 && closedSet_!=completedSets_) {
            closedSet_=completedSets_;setEndedAt_=now_;++setEndRevision_;
        }
        Serial.printf("VOLTRA set summary set=%d reps=%d\n",completedSets_.value_or(-1),*completedReps_);
    } else if(p.size()==45 && p[0]==0x81 && p[1]==0x2b) {
        if(p[2]>3) {
            if(f.type==0x04) standaloneForce_.reset();
            clearRepBoundary();motionAt_=0;
            if(automaticWeightWindow_) cancelWrites("Drop stopped: motion unavailable");
            updateReport();return;
        }
        // kirby 8e1ea1c counters; SDK 79f6c55 live sensor offsets (frame - 11).
        const int rep=int(p[4])*256+p[5];
        if(rep>10000) {
            if(f.type==0x04) standaloneForce_.reset();
            clearRepBoundary();motionAt_=0;
            if(automaticWeightWindow_) cancelWrites("Drop stopped: motion unavailable");
            updateReport();return;
        }
        const bool continuous=motionAt_ && now_>=motionAt_ && now_-motionAt_<=motionFreshMs;
        const auto previousPhase=motionPhase_;
        const bool sameRep=deviceSet_==p[3] && deviceRep_==rep;
        const bool previousSensorsValid=motionPosition_!=0xffff && motionForce_!=0xffff;
        deviceSet_=p[3];deviceRep_=rep;telemetryAt_=motionAt_=now_;++motionRevision_;
        pairedMotion_=pairedMotionUsableForEdit_=false;peerMotionVelocity_=0;
        motionPhase_=p[2];motionForce_=u16(p,11);motionPosition_=u16(p,13);motionVelocity_=int16_t(u16(p,15));
        const bool stationary=std::abs(motionVelocity_)<=stationarySpeedMmPerSec;
        const bool sensorsValid=motionPosition_!=0xffff && motionForce_!=0xffff;
        const bool returnedToIdle=continuous && sameRep && previousSensorsValid && previousPhase==3 && motionPhase_==0;
        if(!continuous || !sameRep || motionPhase_!=0 || !sensorsValid || motionVelocity_>stationarySpeedMmPerSec ||
           (retractingReturn_ && (now_<retractingReturn_->idleAt || now_-retractingReturn_->idleAt>motionFreshMs))) {
            if(retractingReturn_) pendingReturn_.reset();
            retractingReturn_.reset();
        } else if(returnedToIdle && motionVelocity_<-stationarySpeedMmPerSec) {
            // The captured first phase-0 sample was still retracting. Allow
            // the same return to settle within one motion freshness window.
            retractingReturn_=RetractingReturn{*deviceSet_,rep,now_};
        }
        if(f.type==0x04) {
            // Silence residual sensor force only at the known cable home in
            // an idle sample. A stationary extended hold still has real force.
            const auto home=fresh(offset);
            const bool parked=motionPhase_==0 && stationary && home &&
                std::abs(motionPosition_-*home*10)<=cableZeroToleranceCm*10;
            observeStandaloneForce(!parked && motionForce_!=0xffff && motionPosition_!=0xffff
                ? std::optional<int>(motionForce_) : std::nullopt);
        }
        if(completedRepWindow_ && (!continuous || motionPhase_!=0 || !stationary || !sensorsValid ||
           repSet_!=deviceSet_ || completedRep_!=uint32_t(rep) ||
           std::abs(motionPosition_-completedRepPosition_)>automaticWindowDriftMm)) completedRepWindow_=false;
        if(pendingReturn_) {
            const auto candidate=*pendingReturn_;
            // Captured AA82 pull/return counters are n-1 and n. A transition
            // sample still carrying n-1 can arrive before the first return n.
            // It supplies no return or idle proof; both must still report n.
            const bool priorTransition=candidate.adjacentPull && !candidate.sawReturn &&
                motionPhase_==2 && uint32_t(rep)+1==candidate.rep;
            if(!continuous || !sensorsValid || candidate.set!=*deviceSet_ || (candidate.rep!=uint32_t(rep) && !priorTransition) ||
               fresh(motor)!=candidate.motor || fresh(unit)!=candidate.unit || fresh(base)!=candidate.base ||
               motionPhase_==1 || (candidate.sawReturn && motionPhase_==2)) pendingReturn_.reset();
            else if(motionPhase_==3) pendingReturn_->sawReturn=true;
            else if(motionPhase_==0 && candidate.sawReturn) {
                // Local conservative endpoint policy: do not infer ROM from
                // force, elapsed time, position extrema or a rep counter alone.
                if((returnedToIdle || retractingReturn_) && stationary && report_.loadStateKnown && report_.loaded && !report_.autoLoadArmed) {
                    completedRep_=candidate.rep;repSet_=candidate.set;repAt_=now_;++repRevision_;
                    completedRepWindow_=true;completedRepPosition_=motionPosition_;
                    traceReturnBoundary(true);
                    diagnostic("Rep return-to-idle observed set="+std::to_string(candidate.set)+" rep="+std::to_string(candidate.rep));
                }
                if(stationary || !retractingReturn_) pendingReturn_.reset();
            }
        }
        if(stationary) retractingReturn_.reset();
        // Invalidate immediately within notification delivery, even if a later
        // frame in the same BLE batch becomes stationary again.
        if(automaticWeightWindow_ && (!continuous || !automaticWeightWindowCurrent())) cancelWrites("Drop stopped: movement resumed");
        if(now_-telemetryLogAt_>=250) {
            telemetryLogAt_=now_;
            Serial.printf("VOLTRA motion phase=%u set=%d rep=%d posMm=%d speedMmS=%d forceTenthsLb=%d\n",
                unsigned(p[2]),*deviceSet_,rep,motionPosition_,motionVelocity_,motionForce_);
        }
    } else if(p.size()==39 && p[0]==0x80 && p[1]==0x25 && p[2]==1 && p[3]==0) {
        // Retain unknown values as unknown phases, never the previous active
        // phase. Readiness accepts only the explicitly recognized states.
        workoutStatus_=p[4];
        if(*workoutStatus_!=2) {
            clearRepBoundary();
            if(automaticWeightWindow_) cancelWrites("Drop stopped: set ended");
        }
        Serial.printf("VOLTRA workout status=%u\n",unsigned(p[4]));
    }
    updateReport();
}
void PhysicalSession::updateReadback() {
    const bool topologyFresh=twinStatusFresh();
    const bool paired=topologyFresh && twinStatus_->state==twinStatusPaired;
    const bool single=standalone();
    report_.twinDetected=twinObserved_;
    report_.twinStatusFresh=topologyFresh;
    report_.twinAtMs=twinStatus_ ? twinStatusAt_ : 0;
    if(twinStatus_) {
        report_.twinLinkState=twinStatus_->state;
        if(twinStatus_->peerPresent) report_.twinPeerAddress=formatDeviceAddress(twinStatus_->peer);
        if(topologyFresh) report_.twinPeerBattery=twinStatus_->peerBattery;
    }
    if(primaryPeer_) report_.twinPeerAddress=formatDeviceAddress(*primaryPeer_);
    report_.unloadRouteKnown=!readOnlyProbe_ && primaryRouteKnown();
    report_.twin=paired;
    report_.twinKnown=paired || single;
    report_.currentTwinRole=currentTwinRole();
    if(report_.currentTwinRole!=CurrentTwinRole::Unknown) report_.twinRoleAtMs=twinStatusAt_;
    report_.firmwareVersion=firmware_;
    const auto w=fresh(base),u=fresh(unit);
    if(!connected_ || !accepted_ || !w || !u || (*u!=0 && *u!=1)) return;
    report_.unit=*u==0 ? WeightUnit::Pounds : WeightUnit::Kilograms;
    const auto weightsAt=std::min(values_[base].at,values_[unit].at);
    report_.readbackAtMs=weightsAt;
    // The paired scope must have been observed before these weight/unit values.
    // A topology refresh with identical endpoints does not change its scope.
    report_.combinedWeightKnown=paired && weightsAt>twinTopologyAt_;
    report_.readbackKnown=single || report_.combinedWeightKnown;
    // Presentation expires with the oldest evidence defining the weight's
    // scope, including between protocol packets. Newer amounts cannot extend
    // an older A7 pair proof or the current standalone relationship evidence.
    if(paired) report_.readbackAtMs=std::min(weightsAt,twinStatusAt_);
    else if(single) {
        report_.readbackAtMs=std::min({weightsAt,values_[twin].at,values_[remoteCoworker].at});
        if(const auto endpoint=values_.find(pairedDevice);endpoint!=values_.end())
            report_.readbackAtMs=std::min(report_.readbackAtMs,endpoint->second.at);
    }
    const int units=report_.combinedWeightKnown ? 2 : 1;
    // Source-confirmed integer per-unit pounds imply a two-pound total grid.
    // Paired KG combines two native half-KG unit displays, giving a one-KG
    // total step. Wire encoding and the reported ceiling remain profile scoped.
    report_.weightIncrement=report_.combinedWeightKnown ? 2 : 1;
    report_.settings.weight=units==2 ? deviceWeightTicks(int(*w),report_.unit,2,true) :
        convertWeightUnits(int(*w),WeightUnit::Pounds,report_.unit);
    report_.settings.magicMode=fresh(mountain)==1 ? MagicMode::Mountain :
        fresh(inverse)==1 ? MagicMode::InverseChains : MagicMode::Chains;
    const auto c=fresh(chains),e=fresh(eccentric);
    const auto displayed=[&](int raw) {return units==2 ? deviceWeightTicks(raw,report_.unit,2) : convertWeightUnits(raw,WeightUnit::Pounds,report_.unit);};
    report_.settings.magic={c && *c>0,c ? displayed(int(*c)) : 0,false};
    report_.settings.eccentric={e && *e>0,e ? displayed(int(*e)) : 0,false};
    bool modifiers=report_.readbackKnown && modifiersKnown();
    if(modifiers && paired) {
        // A peer/topology change invalidates the scope of cached modifier
        // amounts and their interpretation, even while their age is short.
        for(const auto id:{chains,eccentric,inverse,extraMode,mountain,accessoryDisplayPercent})
            modifiers=modifiers && values_[id].at>twinTopologyAt_;
        if(fresh(accessoryDisplayPercent)==1)
            for(const auto id:{chainsPercent,eccentricPercent})
                modifiers=modifiers && values_[id].at>twinTopologyAt_;
    }
    report_.percentageSupported=modifiers;
    report_.modifierUnitsSelectable=modifiers;
    report_.sharedModifierUnits=true;
    if(modifiers && fresh(accessoryDisplayPercent)==1) {
        report_.settings.magic.value=int(*fresh(percentParameter(true)))/100;report_.settings.magic.percent=true;
        report_.settings.eccentric.value=int(*fresh(percentParameter(false)))/100;report_.settings.eccentric.percent=true;
        report_.settings.magic.enabled=report_.settings.magic.value>0;
        report_.settings.eccentric.enabled=report_.settings.eccentric.value>0;
    }
    report_.magicSupported={modifiers,modifiers,modifiers};report_.eccentricSupported=modifiers;
    if(primaryTwinFresh()) {
        const auto maximum=fresh(maxForce);
        const auto found=values_.find(maxForce);
        if(maximum && *maximum>=5 && *maximum<=65535 && found!=values_.end() && found->second.at>twinTopologyAt_) {
            report_.maxWeight=deviceWeightTicks(int(*maximum),report_.unit,2,true);
            report_.minWeight=deviceWeightTicks(5,report_.unit,2,true);
        }
    }
}
void PhysicalSession::updateReport() {
    const bool wasLoaded=report_.loadStateKnown && report_.loaded;
    const bool autoPresentationTracked=twinAutoPresentationEpoch_==twinTopologyAt_ && primaryTwinFresh();
    report_={};
    updateReadback();
    if(report_.twinDetected && !commandFailed_) status_.clear();
    const auto w=fresh(base),rawMotor=fresh(motor),m=freshMotorMode(),mode=fresh(workout),u=fresh(unit);
    if(!w || !rawMotor || !mode || !u || (*u!=0 && *u!=1)) {standaloneForce_.reset();clearRepBoundary();return;}
    // Ryan dff6227 documents readback 0/1, distinct from write commands 4/5.
    // The October 18 unloaded capture reports 0. Retain recognized legacy
    // report values, but never turn an unknown value into an unloaded state.
    const auto autoState=fresh(autoLoadStatus);
    const int autoMode=twinObserved_ ? pairedAutoMode : autoLoadMotorMode;
    const int autoComplete=twinObserved_ ? pairedAutoComplete : autoLoadComplete;
    const bool knownAuto=m==autoMode && autoState && *autoState>=autoLoadWaiting && *autoState<=autoComplete;
    if(*mode!=1 || !m || (*m!=0 && *m!=1 && *m!=4 && *m!=5 && *m!=38 && *m!=39 && !knownAuto)) {
        if(*mode!=1) clearTwinDisplayTelemetry();
        standaloneForce_.reset();
        clearRepBoundary();
        // A newly unknown/non-training mode must invalidate the previous report
        // immediately. The weight target then remains an unconditional unload,
        // rather than treating an unrecognized motor state as confirmed unloaded.
        if(!commandFailed_) status_=*mode!=1 ?
            (waitingWrite_ && waitingWrite_->first==workout ? "Opening Weight Training..." :
             !entryHandled_ ? "Preparing Weight Training..." : "Weight Training inactive") :
            report_.twinDetected ? "" : "Unknown motor state / tap to unload";
        return;
    }
    trainingSeen_=true;
    if(!readOnlyProbe_ && standalone()) standaloneTrainingSeen_=true;
    // A Weight Training read after verified pairing settles the new scope.
    if(primaryTwinFresh() && values_[workout].at>twinTopologyAt_) standaloneTrainingSeen_=false;
    report_.loadStateKnown=standalone() || primaryTwinFresh();
    const bool loaded=*m==1 || *m==5 || *m==39 || (knownAuto && *autoState==autoComplete);
    const bool autoPresentationInterim=autoPresentationTracked && rawMotor==pairedAutoMode &&
        autoState==14 && *mode==1;
    if(report_.loadStateKnown && ((!loaded && !autoPresentationInterim) ||
       (!wasLoaded && !autoPresentationTracked))) {
        clearTwinDisplayTelemetry();
    }
    if(report_.loadStateKnown && loaded && !wasLoaded) {
        // A genuine new loaded sequence can restart native counters. Keep the
        // event revision monotonic, but require a whole new observed pull.
        twinStairsCompleted_.reset();twinStairsRepAt_=0;clearTwinStairsBoundary();
        deviceSet_.reset();deviceRep_.reset();repSet_.reset();completedRep_=0;
        boundarySet_.reset();
        repAt_=motionAt_=0;motionRevision_=repRevision_=0;
        clearRepBoundary();
    }
    report_.loaded=report_.loadStateKnown && loaded;
    report_.autoLoadArmed=report_.loadStateKnown && (*m==38 || (knownAuto && *autoState!=autoComplete));
    observeTwinAutoPresentation();
    if(!report_.loaded || report_.autoLoadArmed) clearRepBoundary();
    if(!standaloneForceContext()) standaloneForce_.reset();
    report_.autoLoadPhase.reset();report_.autoLoadCountdownMs.reset();report_.autoLoadCountdownAtMs=0;
    if(knownAuto || (*m==38 && autoState && *autoState>=autoLoadWaiting && *autoState<=autoComplete))
        report_.autoLoadPhase=int(*autoState);
    const auto countdown=values_.find(autoLoadCountdown);
    const auto earliestCountdown=twinObserved_ ? twinCountdownPhaseAt_ :
        report_.autoLoadPhase==autoLoadCountdownPhase ? std::optional<uint64_t>(values_[autoLoadStatus].at) : std::nullopt;
    if(report_.autoLoadArmed && report_.autoLoadPhase==autoLoadCountdownPhase && countdown!=values_.end() &&
       earliestCountdown && countdown->second.at>=*earliestCountdown &&
       (!twinObserved_ || *earliestCountdown>twinTopologyAt_) &&
       now_>=countdown->second.at && now_-countdown->second.at<=autoLoadCountdownFreshMs &&
       countdown->second.value>=0 && countdown->second.value<=autoLoadCountdownMaximumMs) {
        report_.autoLoadCountdownMs=int(countdown->second.value);report_.autoLoadCountdownAtMs=countdown->second.at;
    }
    // Paired limits were resolved from fresh primary per-unit reports above.
    // The unchanged standalone resolver retains its scoped fallback behavior.
    if(!primaryTwinFresh()) {
        WeightLimitEvidence limits;limits.model="VOLTRA I";limits.firmware=firmware_;
        limits.twinKnown=standalone();limits.twin=false;
        if(const auto max=fresh(maxForce)) limits.single.pounds=int(*max);
        report_.maxWeight=resolveWeightLimit(limits,report_.unit).ticks;
        report_.minWeight=standalone() ? voltraISingleMinimum(report_.unit) : 0;
    }
    report_.autoLoadSupported=autoLoadConfigurationReady();
    report_.autoUnloadHoldSeconds.reset();
    if(const auto delay=fresh(autoUnloadHoldTime); delay && *delay>=0 && *delay<=10)
        report_.autoUnloadHoldSeconds=int(*delay);
    // Rep/summary events are sparse, not a motion heartbeat. Keep received
    // counts while the connection's core state is fresh. Never use them to
    // infer a stationary cable or authorize automatic resistance changes.
    report_.telemetryValid=telemetryAt_!=0;
    report_.rep=deviceRep_.value_or(0);report_.setNumber=deviceSet_;
    report_.setActive=workoutStatus_ && *workoutStatus_<=4 ? std::optional<bool>(*workoutStatus_==2) : std::optional<bool>{};
    report_.resting=workoutStatus_ && *workoutStatus_<=4 ? std::optional<bool>(*workoutStatus_==3) : std::optional<bool>{};
    report_.setEnding=workoutStatus_ && *workoutStatus_<=4 ? std::optional<bool>(*workoutStatus_==4) : std::optional<bool>{};
    report_.repsStarted=deviceRep_ ? std::optional<bool>(*deviceRep_>0) : std::optional<bool>{};
    report_.completedSets=completedSets_;report_.lastSetReps=completedReps_;
    report_.setEndRevision=setEndRevision_;report_.setEndedAtMs=setEndedAt_;
    report_.motionAtMs=motionAt_;report_.motionRevision=motionRevision_;
    report_.positionMm=motionAt_ ? std::optional<int>(motionPosition_) : std::optional<int>{};
    report_.repAtMs=repAt_;report_.repRevision=repRevision_;
    report_.completedRep=completedRep_;report_.repSet=repSet_;
    const bool live=motionAt_ && now_>=motionAt_ && now_-motionAt_<=motionFreshMs;
    report_.repActive=live && !pairedMotion_ ? std::optional<bool>(motionPhase_!=0) : std::optional<bool>{};
    report_.completedRepWindow=completedRepWindow_ && live && standalone() && report_.loaded && !report_.autoLoadArmed;
    report_.moving=live && (std::abs(motionVelocity_)>stationarySpeedMmPerSec ||
        (pairedMotion_ && primaryTwinFresh() && std::abs(peerMotionVelocity_)>stationarySpeedMmPerSec));
    report_.held=live && !pairedMotion_ && !twinObserved_ && !report_.moving && fresh(offset) &&
        motionPosition_>=*fresh(offset)*10+heldExtensionMm && motionForce_>=heldForceTenthsLb;
    report_.force=standalone() && live ? std::optional<int>(int(std::lround(convertedWeightTicks(motionForce_,WeightUnit::Pounds,report_.unit)/10.0))) : std::optional<int>{};
    // Rest-time register semantics have not been verified on this firmware.
    report_.restSeconds.reset();
    // Capability describes the source-backed base-register path. Execution also
    // requires fresh actual motion and ordinary or completed Auto Load state;
    // never enables loading itself or changes Auto Load settings.
    report_.liveWeightSupported=!twinObserved_ && (settingsReady() || liveWeightReady());
    // kirby 8e1ea1c writes accessory amounts using the same parameter path
    // while loaded. Accept only the already-supported motor 1 / Auto Load 35/14;
    // curve/unit switches and motor reassertion remain excluded.
    report_.liveModifierAmountsSupported=report_.liveWeightSupported;
    report_.manualLiveWeightSupported=primaryTwinFresh() && pairedManualWeightReady();
    report_.receivedAtMs=std::min({values_[base].at,values_[motor].at,values_[workout].at,values_[unit].at});
    if(primaryTwinFresh()) report_.receivedAtMs=std::min(report_.receivedAtMs,twinStatusAt_);
    report_.revision=(standalone() || primaryTwinFresh()) ? ++reportRevision_ : 0;
    if(!busy() && !commandFailed_) status_=settingsReady() || liveWeightReady() ? "" :
        report_.twinDetected ? "" :
        !updateAllowsControls() ? updateBlockReason() : freshDirectMotorMode()==5 ? "Active-set weight change unsupported; send debug log" :
        report_.loaded || report_.autoLoadArmed ? "Unload to adjust" : "Reading control state";
}
TrainingReport PhysicalSession::trainingReport() const {
    auto result=report_;
    if(standaloneForce_ && standaloneForceContext() &&
       now_>=standaloneForce_->at && now_-standaloneForce_->at<=liveForceFreshMs) {
        result.liveForceTenthsLb=int(standaloneForce_->value);
        result.liveForceAtMs=standaloneForce_->at;
    }
    if(const auto context=twinMeasuredForceContext()) {
        const auto current=[&](const auto& reading) {
            return reading && reading->context==*context && now_>=reading->at && now_-reading->at<=liveForceFreshMs;
        };
        const auto& reading=twinRepPhase_ && twinRepPhase_->value==0 && current(twinReturnForce_)
            ? twinReturnForce_ : twinMeasuredForce_;
        if(current(reading)) {
            result.liveForceTenthsLb=reading->tenthsLb;
            result.liveForceAtMs=reading->at;
        }
    }
    result.autoLoadSupported=result.autoLoadSupported && autoLoadConfigurationReady();
    if(const auto* counters=twinCountersForDisplay()) result.twinDisplayCounters=counters->value;
    result.twinWorkoutPresentationReady=twinPresentationContext();
    result.twinAutoFirstRepPending=twinAutoFirstRepPending_;
    if(result.twinWorkoutPresentationReady) {
        result.twinWorkoutPhase=twinWorkoutPhase_;
        if(twinRepPhase_ && twinRepPhase_->at>twinTopologyAt_ && now_>=twinRepPhase_->at &&
           now_-twinRepPhase_->at<=motionFreshMs) {
            result.twinRepActive=twinRepPhase_->value!=0;
            if(twinIdleSince_) result.twinRepIdleMs=twinRepPhase_->at-*twinIdleSince_;
        }
        if(twinIdleSetting_ && now_>=twinIdleSetting_->at && now_-twinIdleSetting_->at<=idleSettingFreshMs)
            result.twinIdleToRestSeconds=int(twinIdleSetting_->value);
    }
    result.completedRepWindow=result.completedRepWindow && completedRepWindow_;
    if(!motionAt_ || now_<motionAt_ || now_-motionAt_>motionFreshMs) result.completedRepWindow=false;
    result.currentTwinRole=currentTwinRole();
    result.twinRoleAtMs=result.currentTwinRole==CurrentTwinRole::Unknown ? 0 : twinStatusAt_;
    result.unloadRouteKnown=!readOnlyProbe_ && primaryRouteKnown();
    if(primaryPeer_) result.twinPeerAddress=formatDeviceAddress(*primaryPeer_);
    if(twinObserved_) {
        result.separateTwinDisplayCounters=true;
        result.twinStatusFresh=twinStatusFresh();
        if(!result.twinStatusFresh) {
            result.twin=result.twinKnown=result.readbackKnown=result.combinedWeightKnown=false;
        }
        if(!primaryTwinFresh()) {
            result.revision=0;result.loadStateKnown=false;result.loaded=result.autoLoadArmed=false;
            result.autoLoadSupported=false;result.autoLoadPhase.reset();result.autoLoadCountdownMs.reset();result.autoLoadCountdownAtMs=0;
        }
        result.manualLiveWeightSupported=!readOnlyProbe_ && pairedManualWeightReady();
        if(!motionAt_ || now_<motionAt_ || now_-motionAt_>motionFreshMs) result.moving=false;
    }
    result.twinStairsSupported=pairedStairsSupported();
    if(result.twinStairsSupported) {
        // Expose control-qualified Stairs observations without changing the
        // existing manual/B4 motion state or presentation-only Auto profile.
        result.setActive=twinWorkoutPhase_ ? std::optional<bool>(*twinWorkoutPhase_==TwinWorkoutPhase::InProgress) : std::nullopt;
        result.resting=twinWorkoutPhase_ ? std::optional<bool>(*twinWorkoutPhase_==TwinWorkoutPhase::Resting) : std::nullopt;
        result.setEnding=twinWorkoutPhase_ ? std::optional<bool>(*twinWorkoutPhase_==TwinWorkoutPhase::Unloading) : std::nullopt;
        const auto context=twinStairsContext();
        const bool motion=context && twinStairsMotion_ && twinStairsMotion_->context==*context &&
            now_>=twinStairsMotion_->at && now_-twinStairsMotion_->at<=motionFreshMs;
        result.held=false;
        if(motion) {
            result.motionAtMs=twinStairsMotion_->at;
            result.motionRevision=twinStairsMotionRevision_;
            result.repActive=twinStairsMotion_->phase!=0;
            result.moving=std::abs(twinStairsMotion_->velocity)>stationarySpeedMmPerSec ||
                std::abs(twinStairsMotion_->peerVelocity)>stationarySpeedMmPerSec;
            result.twinStairsFirstPull=result.moving && twinStairsMotion_->phase==1 &&
                twinStairsMotion_->count.rep==0;
            result.positionMm=twinStairsMotion_->position;
            result.telemetryValid=true;
            result.setNumber=twinStairsMotion_->count.set;result.rep=twinStairsMotion_->count.rep;
            result.repsStarted=result.rep>0;
        }
        result.repAtMs=twinStairsRepAt_;result.repRevision=twinStairsRepRevision_;
        result.completedRep=twinStairsCompleted_ ? twinStairsCompleted_->rep : 0;
        result.repSet=twinStairsCompleted_ ? std::optional<int>(twinStairsCompleted_->set) : std::nullopt;
        result.completedRepWindow=twinStairsWindow_ && twinStairsWindowCurrent(*twinStairsWindow_);
    }
    return result;
}
bool PhysicalSession::unloading() const {
    return waitingWrite_ && waitingWrite_->first==motor && (waitingWrite_->second==4 || waitingWrite_->second==pairedUnloaded);
}
SessionReadiness PhysicalSession::readiness() const {
    SessionReadiness r;
    r.validated=accepted_;r.capabilities.weightTraining=fresh(workout)==1 ? Knowledge::Yes : Knowledge::Unknown;
    if(report_.maxWeight>0) {
        const int maximum=primaryTwinFresh() && fresh(maxForce) ? int(*fresh(maxForce))*2 :
            convertWeightUnits(report_.maxWeight,report_.unit,WeightUnit::Pounds);
        if(maximum>0 && maximum<=65535) r.capabilities.effectiveMaxWeightLbs=uint16_t(maximum);
    }
    const auto cable=fresh(position),zero=fresh(offset);
    if(cable && zero) {
        const auto distance=*cable-*zero;
        r.cableZero=std::abs(distance)<=cableZeroToleranceCm;
        r.cableExtended=distance>cableZeroToleranceCm;
    }
    r.twinSafe=standalone() || primaryTwinFresh();r.minWeightLbs=5;
    const auto m=freshMotorMode();
    const bool unloaded=m==0 || (primaryTwinFresh() && fresh(motor)==4);
    r.ready=!readOnlyProbe_ && accepted_ && activated_ && !unloading() && settingsReady() && unloaded && freshDirectMotorMode()==m && cable && zero && controlObservationsCurrent(true) &&
        fresh(mountLock)==securedMount && loadSafetyStatusSupported() && fresh(autoLoadStatus)==0;
    if(r.cableExtended && r.ready && standalone()) {
        // Use fresh standalone readbacks to classify remote eligibility.
        // These volatile fields do not explain a Twin's native menu.
        const auto direct=fresh(autoLoadEnabled),safety=fresh(autoLoadSafetyEnabled);
        if(direct==0) r.extendedLoad=ExtendedLoadReadiness::SettingsBlocked;
        else if(direct==1 && safety==0) r.extendedLoad=ExtendedLoadReadiness::SafetyCheckOff;
        else if(report_.autoLoadSupported && autoLoadConfigurationReady()) r.extendedLoad=ExtendedLoadReadiness::Guided;
    }
    if(readOnlyProbe_) r.reason=readOnlyControlReason();
    else if(!accepted_) r.reason="Waiting for VOLTRA acceptance";
    else if(!activated_) r.reason="Waiting for VOLTRA activation status";
    else if(twinObserved_ && !primaryTwinFresh()) r.reason="Waiting for VOLTRA connection state";
    else if(!twinObserved_ && (!fresh(twin) || !fresh(remoteCoworker) || (values_.count(pairedDevice) && !fresh(pairedDevice)))) r.reason="Reading VOLTRA link status; try again";
    else if(!standalone() && !primaryTwinFresh()) r.reason="Use VOLTRA controls";
    else if(!updateAllowsControls()) r.reason=updateBlockReason();
    else if(fresh(childLock)!=0) r.reason="Check VOLTRA child lock";
    else if(!settingsReady()) r.reason="Control state unavailable";
    else if(fresh(mountLock)!=securedMount) r.reason="Secure VOLTRA mounting lock";
    else if(!fresh(voidLock)) r.reason="Waiting for fresh VOLTRA safety status";
    else if(!loadSafetyStatusSupported()) r.reason="Safety status "+std::to_string(*fresh(voidLock))+" unrecognized; send debug log";
    else if(unloading()) r.reason="Unloading; wait for device confirmation";
    else if(!fresh(autoLoadStatus)) r.reason="Reading Auto Load status; try again";
    else if(freshMotorMode()==0 && fresh(autoLoadStatus)==autoLoadComplete) r.reason="Waiting for Auto Load reset; tap again when ready";
    else if(fresh(autoLoadStatus)!=0) r.reason="Finish or cancel Auto Load on VOLTRA";
    else if(!freshDirectMotorMode()) r.reason="Reading VOLTRA motor status; try again";
    else if(!cable || !zero) r.reason="Reading cable position; try again";
    else if(!r.ready) r.reason="Waiting for fresh load readiness";
    else if(!r.cableZero) r.reason="Retract cable to load";
    return r;
}
std::string PhysicalSession::diagnosticState() const {
    const auto role=currentTwinRole();
    std::string text="accepted="+std::to_string(accepted_)+" activated="+std::to_string(activated_)+
        " activationKnown="+std::to_string(activationKnown_)+" activationReads="+std::to_string(activationReadAttempts_)+
        " activationAgeMs="+(activationKnown_ && now_>=activationStatusAt_ ? std::to_string(now_-activationStatusAt_) : "missing")+
        " readOnlyProbe="+std::to_string(readOnlyProbe_)+" primaryRouteRevoked="+std::to_string(primaryRouteRevoked_)+" currentTwinRole="+
        (role==CurrentTwinRole::Master ? "master" : role==CurrentTwinRole::Follower ? "follower" : "unknown");
    text+=" directMotor="+(directMotor_ ? std::to_string(directMotor_->value)+"@"+std::to_string(now_>=directMotor_->at ? now_-directMotor_->at : 0)+"ms" : "missing");
    const auto* counter=twinCountersForDisplay();
    text+=" twinCounters={B4="+std::to_string(twinB4CounterFrames_)+"/"+std::to_string(runtimeTargetFrames_)+
        " lastB4="+std::to_string(runtimeTargetSource_)+"/"+std::to_string(runtimeTargetBytes_)+" AA81="+std::to_string(twinAa81Decoded_)+
        "/"+std::to_string(twinAa81Seen_)+" lastAA81="+std::to_string(twinAa81LastProtocol_)+"/"+
        std::to_string(twinAa81LastBytes_)+" AA80="+std::to_string(twinAa80Decoded_)+"/"+std::to_string(twinAa80Seen_)+
        " lastAA80="+std::to_string(twinAa80LastBytes_)+"/"+std::to_string(twinAa80LastStatus_)+" setup="+std::to_string(telemetrySetup_)+
        " directRefresh="+std::to_string(pairedDirectRefreshSent_)+" shown="+
        (!counter ? "none" : twinB4Counters_ && counter==&*twinB4Counters_ ? "B4" : "AA81")+"}";
    if(twinAa81Tails_[0] || twinAa81Tails_[1]) {
        const auto sample=[&](const auto& value) {
            return value ? std::to_string(value->set)+"/"+std::to_string(value->rep)+"/"+
                std::to_string(value->word)+"@"+std::to_string(now_>=value->at ? now_-value->at : 0)+"ms" : "missing";
        };
        text+=" aa81Tail={pull="+sample(twinAa81Tails_[0])+" return="+sample(twinAa81Tails_[1])+"}";
    }
    text+=" twinLatch="+std::to_string(twinObserved_)+" A7={seen="+std::to_string(twinReplySeen_)+
        " bytes="+std::to_string(twinReplyBytes_)+" accepted="+std::to_string(twinReplyAccepted_)+
        " ownMatch="+std::to_string(twinReplyOwnMatch_)+" state="+(twinStatus_ ? std::to_string(twinStatus_->state) : "unknown")+
        " peerPresent="+std::to_string(twinStatus_ && twinStatus_->peerPresent)+
        " peerBattery="+(twinStatus_ && twinStatus_->peerBattery ? std::to_string(*twinStatus_->peerBattery) : "unknown")+
        " ageMs="+(twinStatus_ && now_>=twinStatusAt_ ? std::to_string(now_-twinStatusAt_) : "missing")+
        " detail={"+twinReplyDiagnostic_+"}}";
    // Numeric state only. Never include the client identity, BLE address, name,
    // Wi-Fi details, or paired-device identifier (only its presence is retained).
    for(const auto id:{motor,workout,twin,remoteCoworker,lastCoworkerRole,peerAutoLoadStatus,maxForce,
                       base,unit,position,offset,childLock,otaState,mountLock,voidLock,
                       autoLoadStatus,autoLoadCountdown,autoLoadEnabled,autoLoadSafetyEnabled,pairedDevice,liveWireWeight}) {
        text+=" "+std::to_string(id)+"=";
        const auto it=values_.find(id);
        if(it==values_.end()) text+="missing";
        else text+=std::to_string(it->second.value)+"@"+std::to_string(now_>=it->second.at ? now_-it->second.at : 0)+"ms";
    }
    text+=" B4={seen="+std::to_string(runtimeTargetFrames_)+" source="+std::to_string(runtimeTargetSource_)+
        " bytes="+std::to_string(runtimeTargetBytes_)+" shape="+std::to_string(runtimeTargetShapeValid_)+
        "}";
    text+=" phase="+(workoutStatus_ ? std::to_string(*workoutStatus_) : "unknown")+
        " forceTenthsLb="+std::to_string(motionForce_)+" posMm="+std::to_string(motionPosition_)+
        " motionAgeMs="+(motionAt_ ? std::to_string(now_>=motionAt_ ? now_-motionAt_ : 0) : "missing");
    return text;
}
DeviceEndObservation PhysicalSession::endObservation(uint64_t now) const {
    if(!connected_ || !accepted_ || !mountReleasedAt_ || now<*mountReleasedAt_ ||
        now-*mountReleasedAt_>stateFreshMs || fresh(mountLock)!=releasedMount) return DeviceEndObservation::None;
    if(!standalone() && (!primaryTwinFresh() || *mountReleasedAt_<=twinTopologyAt_)) return DeviceEndObservation::None;
    return DeviceEndObservation::MountLockReleased;
}
TransportResult PhysicalSession::setWeight(uint16_t pounds) {
    auto settings=report_.settings;
    if(twinObserved_) {
        if(pounds%2) {status_="Value is not supported by VOLTRA";return TransportResult::Failed;}
        settings.weight=deviceWeightTicks(pounds/2,report_.unit,2,true);
        if(encodedWeight(settings.weight,true)!=pounds/2) {status_="Value is not supported by VOLTRA";return TransportResult::Failed;}
    } else settings.weight=convertWeightUnits(pounds,WeightUnit::Pounds,report_.unit);
    return setTraining(settings);
}
TransportResult PhysicalSession::setTraining(const TrainingSettings& settings) {
    return setTrainingImpl(settings,false);
}
TransportResult PhysicalSession::setTrainingImpl(const TrainingSettings& settings,bool twinStairs) {
    if(readOnlyProbe_) {status_=readOnlyControlReason();return TransportResult::Unsupported;}
    if(!connected_ || !accepted_) return TransportResult::Disconnected;
    if(twinObserved_ && !primaryTwinFresh()) {status_="Waiting for VOLTRA connection state";return TransportResult::Unsupported;}
    const bool stairsEdit=twinStairs && twinStairsWindow_ && twinStairsWindowCurrent(*twinStairsWindow_) &&
        settings.weight<report_.settings.weight;
    const bool loadedEdit=twinObserved_ ? (pairedManualWeightReady() || stairsEdit) : liveWeightReady();
    if((!settingsReady() && !loadedEdit) || (waitingWrite_ && waitingWrite_->first==motor)) {
        status_=!updateAllowsControls() ? updateBlockReason() : "Unload / wait for fresh control state";return TransportResult::Unsupported;
    }
    const auto same=[](Modifier a,Modifier b) {return a.enabled==b.enabled && a.value==b.value && a.percent==b.percent;};
    const bool baseOnly=report_.loaded && settings.magicMode==report_.settings.magicMode &&
        same(settings.magic,report_.settings.magic) && same(settings.eccentric,report_.settings.eccentric);
    if(report_.loaded) {
        if(twinObserved_ && (!loadedEdit || !baseOnly)) {
            status_="Unload to adjust accessories";return TransportResult::Unsupported;
        }
        if(!twinObserved_ && (!loadedEdit || settings.magicMode!=report_.settings.magicMode ||
           settings.magic.percent!=report_.settings.magic.percent || settings.eccentric.percent!=report_.settings.eccentric.percent)) {
            status_="Unload to switch curve or units";return TransportResult::Unsupported;
        }
    }
    const int mode=int(settings.magicMode);
    if(mode<0 || mode>=int(report_.magicSupported.size()) || !report_.magicSupported[mode] || !modifierUnitsAllowed(report_,settings)) {
        status_="Mode / modifier units unavailable";return TransportResult::Unsupported;
    }
    for(const auto m:{settings.magic,settings.eccentric})
        if(m.value<0 || (m.enabled && (m.value<1 || (m.percent && m.value>300)))) {
            status_="Invalid modifier value";return TransportResult::Failed;
        }
    auto pounds=settings;
    const auto rawBase=encodedWeight(settings.weight,true);
    if(!rawBase) {status_="Outside device limits";return TransportResult::Failed;}
    pounds.weight=*rawBase;
    const auto existingAccessories=baseOnly ? activeAccessoryAmounts() : std::nullopt;
    if(!baseOnly) for(auto* m:{&pounds.magic,&pounds.eccentric}) if(!m->percent) {
        const auto encoded=encodedWeight(m->enabled ? m->value : 0,false);
        if(!encoded) {status_="Value is not supported by VOLTRA";return TransportResult::Failed;}
        m->value=*encoded;
    }
    if(report_.minWeight<1 || settings.weight<report_.minWeight || settings.weight>report_.maxWeight ||
       !weightOnIncrement(report_,settings.weight) ||
       (settings.magic.enabled && !settings.magic.percent && !weightOnIncrement(report_,settings.magic.value)) ||
       (settings.eccentric.enabled && !settings.eccentric.percent && !weightOnIncrement(report_,settings.eccentric.value)) ||
       envelopeHundredths(settings)>report_.maxWeight*100 ||
        (baseOnly ? !existingAccessories || !rawBaseWithAccessoriesFits(*rawBase,*existingAccessories) :
         envelopeHundredths(pounds)>*fresh(maxForce)*100)) {
        status_="Outside device limits";return TransportResult::Failed;
    }
    // Coalesce only new explicit settings intents. Never replay on reconnect,
    // timeout, mode change, or after unload. Do not overwrite an in-flight ACK.
    target_=settings;targetAt_=now_;targetClockPending_=true;targetImmediate_=false;writes_.clear();status_.clear();commandFailed_=false;
    automaticWeightWindow_.reset();
    twinStairsIntent_=stairsEdit ? twinStairsWindow_ : std::nullopt;twinStairsDispatched_=false;
    if(stairsEdit) twinStairsWindow_.reset();
    intentUnit_=report_.unit;intentInterpretation_=fresh(extraMode);intentMaximum_=fresh(maxForce);
    intentLoaded_=report_.loaded;
    liveIntent_=intentLoaded_ ? std::optional<TrainingSettings>(settings) : std::optional<TrainingSettings>{};
    liveBefore_=intentLoaded_ ? std::optional<TrainingSettings>(report_.settings) : std::optional<TrainingSettings>{};
    intentBaseAccessories_=existingAccessories;
    if(!intentDisplay_) intentDisplay_=fresh(accessoryDisplayPercent);
    return TransportResult::Accepted;
}
TransportResult PhysicalSession::setLiveWeight(int ticks) {
    if(readOnlyProbe_) {status_=readOnlyControlReason();return TransportResult::Unsupported;}
    if(twinObserved_) {
        if(busy() || !twinStairsWindow_ || !twinStairsWindowCurrent(*twinStairsWindow_) ||
           ticks>=report_.settings.weight) {
            status_="Drop blocked: waiting for rep end";return TransportResult::Unsupported;
        }
        auto settings=report_.settings;settings.weight=ticks;
        const auto result=setTrainingImpl(settings,true);
        if(result==TransportResult::Accepted) targetImmediate_=true;
        return result;
    }
    if(!report_.loaded || !liveWeightReady() || busy() || !motionAt_ || now_<motionAt_ || now_-motionAt_>motionFreshMs ||
       !deviceSet_ || !deviceRep_ || std::abs(motionVelocity_)>stationarySpeedMmPerSec) {
        status_=freshDirectMotorMode()==5 ? "Active-set drop unsupported; send debug log" : "Drop blocked: fresh loaded state required";
        diagnostic(status_);
        return TransportResult::Unsupported;
    }
    diagnostic("Drop base request ticks="+std::to_string(ticks)+" from="+std::to_string(report_.settings.weight)+
        " unit="+unitName(report_.unit)+" forceTenthsLb="+std::to_string(motionForce_));
    auto s=report_.settings;s.weight=ticks;
    const auto result=setTraining(s);
    if(result==TransportResult::Accepted) {
        targetImmediate_=true;
        automaticWeightWindow_=AutomaticWeightWindow{motionPhase_,*deviceSet_,*deviceRep_,motionPosition_};
    }
    return result;
}
void PhysicalSession::prepareWrites(const TrainingSettings& s) {
    const auto add=[&](uint16_t id,int value,int bytes) {writes_.push_back({id,value,bytes});};
    const auto rawBase=encodedWeight(s.weight,true);
    if(!rawBase) {cancelWrites("Value is not supported by VOLTRA");return;}
    const int pounds=*rawBase;
    const int oldBase=int(*fresh(base)); // Control readiness was checked before planning.
    if(intentBaseAccessories_) {
        if(!rawBaseWithAccessoriesFits(pounds,*intentBaseAccessories_)) {cancelWrites("Outside device limits");return;}
        if(pounds!=oldBase) add(base,pounds,2);
        return;
    }
    const auto magicWire=s.magic.percent ? std::optional<int>(s.magic.value*100) : encodedWeight(s.magic.value,false);
    const auto eccentricWire=s.eccentric.percent ? std::optional<int>(s.eccentric.value*100) : encodedWeight(s.eccentric.value,false);
    if((s.magic.enabled && !magicWire) || (s.eccentric.enabled && !eccentricWire)) {
        cancelWrites("Value is not supported by VOLTRA");return;
    }
    // Monotone envelope ordering: reductions first, then increases. An unchanged
    // modifier is never cleared/restored. Changing IC must not disturb EO.
    if(pounds<oldBase) add(base,pounds,2);
    const auto modifiers=[&](bool decreases) {
        for(const bool magic:{true,false}) {
            const auto m=magic ? s.magic : s.eccentric;
            const auto id=m.percent ? percentParameter(magic) : magic ? chains : eccentric;
            const auto encoded=magic ? magicWire : eccentricWire;
            const int value=!m.enabled ? 0 : *encoded;
            const int current=int(*fresh(id));
            if(decreases ? value<current : value>current) add(id,value,width(id));
        }
    };
    modifiers(true);
    const int direction=s.magicMode==MagicMode::InverseChains ? 1 : 0;
    const int mountainCurve=s.magicMode==MagicMode::Mountain ? 1 : 0;
    // Clear the previous special curve before enabling another. Never enable
    // both switches, and never touch EO just because the chain style changed.
    if(!intentLoaded_) {
        if(!direction && fresh(inverse)!=0) add(inverse,0,1);
        if(!mountainCurve && fresh(mountain)!=0) add(mountain,0,1);
        if(direction && fresh(inverse)!=1) add(inverse,1,1);
        if(mountainCurve && fresh(mountain)!=1) add(mountain,1,1);
    }
    if(pounds>oldBase) add(base,pounds,2);
    modifiers(false);
}
TransportResult PhysicalSession::setLoaded(bool loaded) {
    if(readOnlyProbe_) {status_=readOnlyControlReason();return TransportResult::Unsupported;}
    if(!connected_) return TransportResult::Disconnected;
    if(loaded) {
        const auto ready=readiness();
        if(busy() || !ready.validated || !ready.ready || !ready.cableZero || !ready.twinSafe ||
           !settingsReady() || !activated_ || fresh(base).value_or(0)<ready.minWeightLbs ||
           !weightOnIncrement(report_,report_.settings.weight)) {
            status_=ready.reason.empty() ? "VOLTRA not ready" : ready.reason;return TransportResult::Unsupported;
        }
        commandFailed_=false;status_.clear();
        return writeParameter(motor,motorCommand(true),2) ? TransportResult::Accepted : TransportResult::Failed;
    }
    // Explicit unload remains available even if state is unknown or another request is pending.
    entryHandled_=true; // Cancel any connection-time mode entry too.
    twinReentryPending_=false;
    if(twinObserved_ && !primaryRouteKnown()) {
        diagnostic("Twin unload refused: no established primary route");
        cancelWrites("Use VOLTRA to unload");
        return TransportResult::Unsupported;
    }
    cancelWrites("");
    status_="Unloading; wait for device confirmation";
    return writeParameter(motor,motorCommand(false),2) ? TransportResult::Accepted : TransportResult::Failed;
}
TransportResult PhysicalSession::triggerAutoLoad() {
    if(readOnlyProbe_) {status_=readOnlyControlReason();return TransportResult::Unsupported;}
    const auto ready=readiness();
    if(!connected_ || !accepted_) return TransportResult::Disconnected;
    if(busy() || !ready.ready || !ready.twinSafe || !settingsReady() || !activated_ ||
       !report_.autoLoadSupported || !autoLoadConfigurationReady() ||
       fresh(autoLoadStatus)!=0 || fresh(base).value_or(0)<ready.minWeightLbs ||
       !weightOnIncrement(report_,report_.settings.weight)) {
        status_=ready.reason.empty() ? "Auto Load unavailable" : ready.reason;return TransportResult::Unsupported;
    }
    // Official-app captured AA12: one trigger, no setting changes / bypass / retry.
    commandFailed_=false;status_.clear();
    if(!send(0xaa,{0x12})) return TransportResult::Failed;
    if(twinObserved_) pairedRefreshPending_=true;
    else singleAutoFollowup_=SingleAutoFollowup::ReadStatus;
    waitingWrite_=std::make_pair(motor,twinObserved_ ? pairedAutoMode : 38);waitingAt_=now_;return TransportResult::Accepted;
}
void PhysicalSession::pollState(size_t group) {
    pollAt_[group]=now_;
    switch(group) {
    case 0:
        if(autoLoadCountdownSupported_) read({base,motor,workout,unit,autoLoadStatus,autoLoadCountdown});
        else read({base,motor,workout,unit,autoLoadStatus});
        break;
    case 1:read({chains,eccentric,inverse,extraMode,percentParameter(true),percentParameter(false),mountain,accessoryDisplayPercent});break;
    case 2:
        if(pairedReadSupported_) read({childLock,otaState,twin,remoteCoworker,maxForce,pairedDevice});
        else read({childLock,otaState,twin,remoteCoworker,maxForce});
        break;
    case 3:read({position,offset,battery,autoLoadEnabled,autoLoadSafetyEnabled});break;
    case 4:
        // Probe newer fields separately first. Only a successful direct read
        // permits joining the five critical groups, preserving their bandwidth.
        if(autoUnloadReadSupported_) read({mountLock,voidLock,autoUnloadHoldTime});
        else read({mountLock,voidLock});
        break;
    }
}
bool PhysicalSession::enterTrainingOnConnect() {
    if(readOnlyProbe_) return false;
    if(entryHandled_ || busy()) return false;
    const auto mode=fresh(workout),m=freshMotorMode();
    if(!mode || !m) return false;
    if(*mode==1) {entryHandled_=true;twinReentryPending_=false;return false;}
    // User-authorized connection setup: enter from the idle home screen only.
    // Never interrupt another workout, unload automatically, or issue a load.
    if(*mode!=0 || (*m!=0 && *m!=4)) {
        entryHandled_=true;status_="Finish current workout on VOLTRA";return false;
    }
    if((!standalone() && !primaryTwinFresh()) || fresh(childLock)!=0) return false;
    if(twinReentryPending_ && (!twinReentryAllowed_ || !primaryTwinFresh() || !directWorkoutCurrent() ||
       directWorkout_->at<=twinTopologyAt_ || !directIdleCurrent() || directIdle_->at<directWorkout_->at)) return false;
    if(!updateAllowsControls()) {status_=updateBlockReason();return false;}
    entryHandled_=true;twinReentryPending_=false;status_="Opening Weight Training...";
    // Android da514d2 enterWeightTrainingPayload: 20400 uint8 = 1.
    // One attempt per connection, confirmed by mode readback, never retried.
    writeParameter(workout,1,1);
    return true;
}
bool PhysicalSession::handleWorkoutExit() {
    if(readOnlyProbe_ || !trainingSeen_) return false;
    const auto mode=fresh(workout),motorState=freshMotorMode();
    const bool idleExit=mode && *mode!=1 && (motorState==0 || motorState==4) &&
        values_[motor].at>=values_[workout].at;
    if(!workoutExitCheck_) {
        if(!idleExit) return false;
        // A7 can arrive first. Carry the joining scope only briefly, and
        // require new live role/idle evidence before acting on it.
        const bool recentlyJoined=standaloneTwinJoinedAt_ && now_>=*standaloneTwinJoinedAt_ &&
            now_-*standaloneTwinJoinedAt_<workoutExitTwinWindowMs;
        if(mode==0 && (standaloneTrainingSeen_ || recentlyJoined)) {
            workoutExitCheck_=WorkoutExitCheck{now_,values_[workout].at,0};
            if(!unloading()) cancelWrites("Checking for Twin");
            diagnostic("Idle Weight Training exit; checking current Twin role");
        } else {
            // Ordinary mode changes, including on a settled Twin, keep the
            // original exit behavior. Never disconnect on unknown/loaded motor.
            cancelWrites("VOLTRA left Weight Training; reconnect");
            connectionFailure_=true;transport_.disconnect();return true;
        }
    }
    const auto check=*workoutExitCheck_;
    const bool expired=now_<check.startedAt || now_-check.startedAt>=workoutExitTwinWindowMs;
    const bool idle=mode && directIdleCurrent() && directIdle_->at>=values_[workout].at && !unloading();
    const bool primary=primaryTwinFresh() && twinStatusAt_>=check.observedAt;
    const bool resumedSingle=mode==1 && standalone() && twinStatusFresh() && twinStatus_->state==twinStatusAlone &&
        twinStatusAt_>=check.observedAt && directWorkoutCurrent() && directWorkout_->at>=check.observedAt && report_.loadStateKnown;
    if(resumedSingle) {
        workoutExitCheck_.reset();
        entryHandled_=true;
        updateReport();
        diagnostic("Standalone Weight Training resumed on VOLTRA");
    } else if(!expired && primary && (mode==1 || (mode==0 && idle && directIdle_->at>twinTopologyAt_ &&
              directWorkoutCurrent() && directWorkout_->at>twinTopologyAt_))) {
        // Fresh same-link primary. If it is still home, resume only the normal
        // guarded one-time training entry, after leaving this read-only check.
        workoutExitCheck_.reset();
        standaloneTrainingSeen_=false;
        standaloneTwinJoinedAt_.reset();
        trainingSeen_=entryHandled_=mode==1;
        twinReentryPending_=mode==0;
        updateReport();
        diagnostic("Twin controller confirmed after Weight Training exit");
    } else if(expired && idle) {
        cancelWrites("VOLTRA left Weight Training; reconnect");
        connectionFailure_=true;transport_.disconnect();return true;
    }
    return false;
}
void PhysicalSession::pollWorkoutExit() {
    auto& check=*workoutExitCheck_;
    if(now_>=check.startedAt && now_-check.startedAt<workoutExitTwinWindowMs &&
       check.topologyReads<workoutExitTwinReads && (!check.topologyReads || now_-twinPollAt_>=criticalPollIntervalMs)) {
        ++check.topologyReads;
        twinPollAt_=now_;
        send(twinStatusCommand,{});
    } else if(!pollAt_[0] || now_-pollAt_[0]>=workoutExitIdlePollMs) {
        // Renew the direct motor, workout and Auto reset observation. No
        // workout entry, settings write or motor action runs on this path.
        pollState(0);
    } else if(!pollAt_[2] || now_-pollAt_[2]>=criticalPollIntervalMs) pollState(2);
}
void PhysicalSession::tick(uint64_t now) {
    now_=now;if(!connected_) return;
    if(twinStairsIntent_ && !twinStairsWindowCurrent(*twinStairsIntent_))
        cancelWrites("Drop stopped: rep window passed");
    if(twinStairsMotion_) {
        const auto context=twinStairsContext();
        if(!context || !(twinStairsMotion_->context==*context) || now_<twinStairsMotion_->at ||
           now_-twinStairsMotion_->at>motionFreshMs) clearTwinStairsBoundary();
    }
    if(twinMeasuredForce_ || twinReturnForce_) {
        const auto context=twinMeasuredForceContext();
        const auto expired=[&](const auto& reading) {
            return reading && (!context || !(reading->context==*context) || now_<reading->at ||
                now_-reading->at>liveForceFreshMs);
        };
        if(expired(twinMeasuredForce_)) clearTwinMeasuredForce();
        else if(expired(twinReturnForce_)) twinReturnForce_.reset();
    }
    if(standaloneForce_ && (now_<standaloneForce_->at || now_-standaloneForce_->at>liveForceFreshMs ||
       !standaloneForceContext())) standaloneForce_.reset();
    if(twinIdleSince_ && (!twinPresentationContext() || !twinRepPhase_ ||
       now_<twinRepPhase_->at || now_-twinRepPhase_->at>motionFreshMs)) twinIdleSince_.reset();
    if(!motionAt_ || now_<motionAt_ || now_-motionAt_>motionFreshMs) clearRepBoundary();
    if(automaticWeightWindow_ && !automaticWeightWindowCurrent()) cancelWrites("Drop stopped: motion window passed");
    if(connectionClockPending_) {connectedAt_=now_;connectionClockPending_=false;}
    if(!readOnlyProbe_ && twinObserved_ && !primaryTwinFresh() && busy() && !unloading())
        cancelWrites("Waiting for VOLTRA connection state");
    if(handleWorkoutExit()) return;
    // Input arrives after the previous protocol tick, possibly after a blocking
    // GATT operation. Start quiet time on this fresh loop instead of backdating it.
    if(target_ && targetClockPending_) {targetAt_=now;targetClockPending_=false;}
    // tick() time predates a synchronous GATT write. Start the settling deadline
    // on the next loop, after that write completes, rather than backdating it.
    if(bootstrapWriteJustCompleted_) {lastWrite_=now;bootstrapWriteJustCompleted_=false;}
    if(!accepted_ && now_-connectedAt_>30000) { status_="VOLTRA session timed out";connectionFailure_=true;transport_.disconnect();return; }
    if(waitingWrite_ && now_-waitingAt_>writeConfirmationMs) cancelWrites("No device confirmation; stopped");
    if(busy() && intentUnit_ && now_-targetAt_>settingsDeadlineMs) cancelWrites("Settings request expired; stopped");
    const auto pacing=bootstrap_==1 ? helloSettleMs : bootstrap_==2 ? initPacingMs : readPacingMs;
    if(now_-lastWrite_<pacing) return;
    if(bootstrap_==0) {
        if(sendHello()) ++bootstrap_;
    } else if(bootstrap_==1) {if(send(0xff,{0,0xaa},0xaa,0xd2,0x08)) ++bootstrap_;}
    else if(bootstrap_==2) {Bytes payload{0x81,0x10};payload.insert(payload.end(),identity_.begin(),identity_.end());if(send(0x27,payload)) ++bootstrap_;}
    else if(accepted_) {
        if(workoutExitCheck_ && !readOnlyProbe_) {pollWorkoutExit();return;}
        // A read-only selection or Devices probe needs topology first. Request
        // it once before activation and the broader parameter sweep. Later A7
        // polls retain the normal cadence; this never grants control by itself.
        if(readOnlyProbe_ && !twinPollAt_) {
            twinPollAt_=now_;send(twinStatusCommand,{});return;
        }
        // Steven's captured bootstrap reads AB01 before ordinary state sweeps.
        // Do not put the first activation observation behind optional work,
        // continuous edits, or a saturated critical-poll schedule. This is a
        // query only: a reply never replays an earlier load/Auto intent.
        if(!activationKnown_ && activationReadAttempts_<activationInitialReadAttempts &&
           (!activationReadAttempts_ || now_<activationReadAt_ || now_-activationReadAt_>=activationRetryIntervalMs)) {
            activationReadAt_=now_;++activationReadAttempts_;
            send(0xab,{1});return;
        }
        const bool twinStairsReadback=twinStairsDispatched_ && waitingWrite_ && waitingWrite_->first==base &&
            pairedStairsSupported() && report_.loadStateKnown && report_.loaded && !report_.autoLoadArmed;
        const bool twinLoadedEdit=twinStairsIntent_ ? twinStairsWindowCurrent(*twinStairsIntent_) :
            twinStairsReadback || pairedManualWeightReady();
        if(busy() && intentUnit_ && (!(intentLoaded_ ? (twinObserved_ ? twinLoadedEdit : liveWeightReady()) : settingsReady()) || report_.unit!=*intentUnit_ ||
           !liveAccessoriesExpected() ||
           fresh(extraMode)!=intentInterpretation_ || fresh(maxForce)!=intentMaximum_ ||
           (!(waitingWrite_ && waitingWrite_->first==accessoryDisplayPercent) && fresh(accessoryDisplayPercent)!=intentDisplay_))) {
            cancelWrites(!updateAllowsControls() ? updateBlockReason() : "Control state changed; request stopped");
        }
        // Steven 1c14860 and Android da514d2 both follow explicit AA12 with a
        // status read then AA13{1}, including standalone. Keep these two paced
        // observations ahead of recurring polls so they cannot starve. Consume
        // each stage before sending: never retry the trigger or this follow-up.
        if(singleAutoFollowup_!=SingleAutoFollowup::None) {
            if(readOnlyProbe_ || !standalone() || fresh(workout)!=1) {
                singleAutoFollowup_=SingleAutoFollowup::None;
            } else if(singleAutoFollowup_==SingleAutoFollowup::ReadStatus) {
                singleAutoFollowup_=SingleAutoFollowup::RefreshStream;
                if(!read({motor,autoLoadStatus})) singleAutoFollowup_=SingleAutoFollowup::None;
                return;
            } else {
                singleAutoFollowup_=SingleAutoFollowup::None;
                if(send(0xaa,{0x13,1})) diagnostic("Auto Load vendor state refresh sent");
                return;
            }
        }
        // The normal sweep can occupy every paced turn on a slow link. Give
        // the captured AA13 state refresh one priority turn for a confirmed
        // direct Twin load. A fresh direct motor read must agree with the
        // current loaded report. Pending controls retain their own ordering.
        if(!pairedDirectRefreshSent_ && !busy() && twinCounterContext() && directMotor_ &&
           directMotor_->at>twinTopologyAt_ && fresh(autoLoadStatus)==0 &&
           (!pairedRefreshAt_ || now_-pairedRefreshAt_>=pairedRefreshIntervalMs)) {
            const auto motor=freshMotorMode();
            if((motor==1 || motor==5) && freshDirectMotorMode()==motor) {
                pairedDirectRefreshSent_=true;
                pairedRefreshPending_=false;pairedRefreshAt_=now_;
                if(send(0xaa,{0x13,1})) diagnostic("Twin Live refresh sent");
                return;
            }
        }
        // Deadline-based group scheduling keeps readiness fresh even while a
        // sequence of settings and readbacks occupies the link. Track requests,
        // not optional-field replies, so an unsupported field cannot monopolize it.
        const auto oldest=std::min_element(pollAt_.begin(),pollAt_.end());
        if(!(target_ && targetImmediate_ && !waitingWrite_) && (*oldest==0 || now_-*oldest>=criticalPollIntervalMs)) {
            pollState(size_t(oldest-pollAt_.begin()));return;
        }
        if(enterTrainingOnConnect()) return;
        // EP_STATUS is topology-only. Run behind critical group deadlines;
        // an unsupported request must not monopolize the state scheduler.
        if(!twinPollAt_ || now_-twinPollAt_>=criticalPollIntervalMs) {
            twinPollAt_=now_;send(twinStatusCommand,{});return;
        }
        if(!readOnlyProbe_ && primaryTwinFresh() && (pairedRefreshPending_ ||
           (report_.loadStateKnown && report_.loaded && (!pairedRefreshAt_ || now_-pairedRefreshAt_>=pairedRefreshIntervalMs)))) {
            pairedRefreshPending_=false;pairedRefreshAt_=now_;send(0xaa,{0x13,1});return;
        }
        // Follow the device's countdown without starving the critical groups
        // above. This emits reads only, never a resistance trigger or retry.
        const bool followingAuto=report_.autoLoadArmed || (waitingWrite_ && waitingWrite_->first==motor &&
            (waitingWrite_->second==38 || waitingWrite_->second==pairedAutoMode));
        if(followingAuto && now_-autoLoadPollAt_>=autoLoadPollIntervalMs) {
            autoLoadPollAt_=now_;
            const bool twinCountdown=!readOnlyProbe_ && twinCountdownPhaseAt_ && !unloading() && report_.autoLoadArmed &&
                report_.autoLoadPhase==autoLoadCountdownPhase && primaryTwinFresh();
            if(autoLoadCountdownSupported_) {
                if(twinCountdown && bleTrace_) countTrace(bleTrace_->countdownReads);
                read({motor,autoLoadStatus,autoLoadCountdown});
            } else if(twinCountdown && twinCountdownProbes_<twinCountdownProbeLimit) {
                // An idle capability probe can miss an active-only Twin value.
                ++twinCountdownProbes_;
                if(bleTrace_) countTrace(bleTrace_->countdownReads);
                read({autoLoadCountdown});
            }
            else if(!autoLoadCountdownProbed_) {autoLoadCountdownProbed_=true;read({autoLoadCountdown});}
            else read({motor,autoLoadStatus});
            return;
        }
        if(!waitingWrite_ && target_ && (targetImmediate_ || now_-targetAt_>=settingsQuietMs)) {
            const int display=target_->magic.percent ? 1 : 0;
            if(fresh(accessoryDisplayPercent)!=display) {
                // Switch only while unloaded; read it back before planning any
                // amount writes against the newly authoritative registers.
                intentDisplay_=display;unitSwitchAt_=now_;
                if(!writeParameter(accessoryDisplayPercent,display,1)) cancelWrites("Unit switch failed");
                return;
            }
            if(unitSwitchAt_ && (values_[chains].at<=unitSwitchAt_ || values_[eccentric].at<=unitSwitchAt_ ||
               values_[chainsPercent].at<=unitSwitchAt_ || values_[eccentricPercent].at<=unitSwitchAt_)) {
                pollState(1);return;
            }
            unitSwitchAt_=0;
            prepareWrites(*target_);target_.reset();targetImmediate_=false;
        }
        if(!waitingWrite_ && !writes_.empty()) {
            const auto step=writes_.front();writes_.pop_front();
            if(twinStairsIntent_ && (step.id!=base || !writes_.empty() || !twinStairsWindowCurrent(*twinStairsIntent_) ||
               !fresh(base) || step.value>=*fresh(base))) {
                cancelWrites("Drop stopped: rep window passed");return;
            }
            if(automaticWeightWindow_) {
                if(step.id!=base || !automaticWeightWindowCurrent()) {
                    cancelWrites("Drop stopped: motion window passed");return;
                }
                // Movement after an issued base write must not cancel its
                // readback or pretend the already-sent command was withdrawn.
                automaticWeightWindow_.reset();
            }
            if(!writeParameter(step.id,step.value,step.bytes)) cancelWrites("Settings write failed; stopped");
            else if(twinStairsIntent_) {
                // Exactly one base write. Movement can no longer withdraw a
                // command already sent; retain only normal direct readback.
                twinStairsIntent_.reset();twinStairsDispatched_=true;
            }
            return;
        }
        if(waitingWrite_) {
            if(waitingWrite_->first==motor) read({motor,autoLoadStatus});
            else read({waitingWrite_->first});
            return;
        }
        if(!target_) {intentUnit_.reset();intentInterpretation_.reset();intentMaximum_.reset();intentDisplay_.reset();liveIntent_.reset();liveBefore_.reset();intentBaseAccessories_.reset();twinStairsDispatched_=false;}
        if(!liveWeightProbed_) {
            liveWeightProbed_=true;read({liveWireWeight});return;
        }
        if(!autoLoadCountdownProbed_) {
            // Probe optional display telemetry alone; an unsupported register
            // must never invalidate the required core-state response.
            autoLoadCountdownProbed_=true;read({autoLoadCountdown});return;
        }
        if(!readOnlyProbe_ && !telemetrySubscribed_) {
            Bytes payload{1,0};
            if(telemetrySetup_++==0) {
                append16(payload,telemetrySubscribe);
                for(int i=0;i<4;++i) payload.push_back(uint8_t(fitnessNotificationMask>>(i*8)));
            } else {
                append16(payload,telemetryRate);payload.push_back(telemetryHz);telemetrySubscribed_=true;
            }
            send(0x11,payload);return; // Notification selection only; no load/settings replay.
        }
        if(pollTwinIdleSetting()) return;
        if(backgroundRead_++%2) {
            switch(infoRead_++%11) {
            case 0:read({pairedDevice});break;
            case 1:read({autoUnloadHoldTime});break;
            case 2:send(0x74,{});break;
            case 3:send(0x77,{0});break;
            case 4:send(0x77,{1});break;
            case 5:
                // Keep ordinary status monitoring after the priority budget,
                // including late recovery from an initially missing reply.
                if(activationKnown_ || activationReadAttempts_>=activationInitialReadAttempts) send(0xab,{1});
                break;
            case 6:read({chainsPercent,eccentricPercent,legacyChainsPercent,legacyEccentricPercent});break;
            case 7:read({21028,21273,21716,telemetryRate,telemetrySubscribe});break;
            case 8:if(!readOnlyProbe_) send(0xaa,{0x13,1});break; // Captured vendor state refresh, no resistance write.
            case 9:read({lastCoworkerRole});break; // Historical role is diagnostic only.
            case 10:read({peerAutoLoadStatus});break; // Unknown peer enum, no readiness inference.
            }
        } else pollState(0);
    }
}
}
#endif
