#pragma once
#if !defined(VOLTRA_PHYSICAL) || defined(VOLTRA_OFFLINE) || defined(VOLTRA_SIMULATOR)
#error "Physical sessions must only be linked into normal firmware"
#endif
#include "controller/ControlSession.h"
#include "ble/BleTransport.h"
#include "FrameParser.h"
#include "TwinStatus.h"
#include <map>
#include <array>
#include <deque>
namespace voltra {
class PhysicalSession final : public ControlSession {
public:
    PhysicalSession(BleTransport&,const std::array<uint8_t,16>& clientIdentity,
                    std::optional<std::array<uint8_t,6>> helloIdentity = {});
    bool prepareConnection() override;
    void connectionChanged(bool) override;
    void setSelectedAddress(std::string) override;
    bool setReadOnlyProbe(bool) override;
    bool readOnlyProbe() const override { return readOnlyProbe_; }
    bool twinHandoffIdle() const override;
    bool checkingTwinAfterWorkoutExit() const override { return workoutExitCheck_.has_value(); }
    void allowTwinWorkoutReentry(bool allowed) override { twinReentryAllowed_=allowed; }
    void notification(const std::string&,const Bytes&) override;
    void tick(uint64_t) override;
    bool accepted() const override { return accepted_; }
    bool busy() const override { return waitingWrite_.has_value() || !writes_.empty() || target_.has_value(); }
    bool unloading() const override;
    bool commandFailed() const override { return commandFailed_; }
    const std::string& status() const override { return status_; }
    std::string diagnosticState() const override;
    void setBleTraceEnabled(bool) override;
    std::vector<std::string> bleTraceReport() const override;
    DeviceEndObservation endObservation(uint64_t now) const override;
    SessionReadiness readiness() const override;
    TrainingReport trainingReport() const override;
    TransportResult setWeight(uint16_t) override;
    TransportResult setLoaded(bool) override;
    TransportResult setTraining(const TrainingSettings&) override;
    TransportResult setLiveWeight(int ticks) override;
    void cancelTraining() override {
        singleAutoFollowup_=SingleAutoFollowup::None;
        if(intentUnit_ && !unloading()) cancelWrites("");
    }
    TransportResult triggerAutoLoad() override;
private:
    BleTransport& transport_;
    std::array<uint8_t,16> identity_;
    std::array<uint8_t,6> helloIdentity_{};
    std::array<FrameParser,3> parsers_; // Command, transport and telemetry response.
    std::array<uint64_t,3> fragmentAt_{};
    enum class TraceSampleKind { Workout, Pull, Return, SingleB4, TwinB4, TwinB4Negative, RepPull, RepReturn, IdleOrProgress, Count };
    struct TraceWindow { uint8_t offset=0, size=0; };
    struct TraceSample {
        uint32_t ms=0, link=0;
        uint8_t channel=0, command=0;
        uint16_t protocol=0, payloadBytes=0;
        bool twin=false;
        std::array<TraceWindow,4> windows{};
        std::array<uint8_t,20> bytes{};
    };
    struct TwinForceFrame {
        uint64_t at, topologyAt;
        uint16_t motor, sequence, set, rep, localForce, peerForce, word43, word66;
        uint8_t phase;
        bool sameRepPhase(const TwinForceFrame& other) const {
            return topologyAt==other.topologyAt && motor==other.motor && set==other.set &&
                rep==other.rep && phase==other.phase;
        }
    };
    struct TwinForceReading {
        TwinForceFrame frame;
        unsigned link;
        uint16_t value, replyDelayMs;
    };
    struct TwinForceRequest {
        TwinForceFrame frame;
        uint64_t at;
        size_t index;
        bool continuous=true;
    };
    struct BleTrace {
        uint64_t startedAt=0;
        unsigned links=0, workoutLink=0;
        struct Channel { unsigned notifications=0, frames=0, b4Headers=0; };
        std::array<Channel,3> channels{};
        unsigned b4Frames=0;
        uint16_t b4Protocol=0, b4PayloadBytes=0, aa81PayloadBytes=0, aa94PayloadBytes=0;
        std::array<unsigned,8> vendorFrames{}; // AA80–AA86, AA94.
        std::array<TraceSample,size_t(TraceSampleKind::Count)> samples{};
        std::optional<int64_t> rate, mask;
        std::optional<uint64_t> idleStartedAt;
        uint64_t idleLastAt=0;
        std::string lastState;
        unsigned returnMarkers=0, returnEndpoints=0;
        unsigned countdownReads=0, countdownReplies=0;
        std::string returnGate;
        std::optional<TwinForceFrame> twinForceFrame;
        std::optional<TwinForceRequest> twinForceRequest;
        std::optional<uint64_t> twinForceReadAt;
        struct TwinForcePhase {
            std::array<std::optional<TwinForceReading>,2> readings;
            size_t attempts=0;
        };
        std::array<TwinForcePhase,2> twinForcePhases{};
    };
    std::optional<BleTrace> bleTrace_;
    std::string bleTraceState() const;
    void traceFrame(size_t channel,const Frame&);
    void traceSample(TraceSampleKind,size_t channel,const Frame&,std::initializer_list<TraceWindow>);
    void traceReturnBoundary(bool endpoint);
    std::optional<uint16_t> twinForceTraceMotor() const;
    void clearTwinForceTraceFrame();
    bool pollTwinForceTrace();
    void traceTwinForceReply(uint16_t);
    struct Observed { int64_t value; uint64_t at; };
    std::map<uint16_t,Observed> values_;
    std::optional<Observed> directMotor_;
    std::optional<Observed> directIdle_; // Motor and Auto reset in the same parameter response.
    std::optional<Observed> directWorkout_; // Workout and motor in the same parameter response.
    std::optional<uint64_t> mountReleasedAt_;
    std::optional<DeviceAddress> selectedAddress_;
    std::optional<TwinStatus> twinStatus_;
    std::optional<DeviceAddress> primaryPeer_;
    bool primaryRouteRevoked_=false;
    enum class PairedMotorFamily { Native, Legacy };
    std::optional<PairedMotorFamily> pairedMotorFamily_;
    uint64_t twinStatusAt_=0,twinTopologyAt_=0,twinPollAt_=0;
    bool twinObserved_=false,twinReplyOwnMatch_=false,twinReplyAccepted_=false,twinReplySeen_=false;
    size_t twinReplyBytes_=0;
    std::string twinReplyDiagnostic_;
    uint64_t twinDiagnosticAt_=0;
    std::deque<std::pair<uint8_t,uint16_t>> seen_;
    TrainingReport report_;
    std::string status_,firmware_;
    uint64_t now_=0,connectedAt_=0,lastWrite_=0,reportRevision_=0;
    uint16_t sequence_=0;
    size_t bootstrap_=0,backgroundRead_=0,infoRead_=0;
    std::array<uint64_t,5> pollAt_{};
    bool pairedReadSupported_=false,autoUnloadReadSupported_=false;
    bool autoLoadCountdownProbed_=false,autoLoadCountdownSupported_=false;
    std::optional<uint64_t> twinCountdownPhaseAt_;
    unsigned twinCountdownProbes_=0;
    uint64_t autoLoadPollAt_=0;
    uint64_t pairedRefreshAt_=0;
    bool pairedRefreshPending_=false, pairedDirectRefreshSent_=false;
    enum class SingleAutoFollowup { None, ReadStatus, RefreshStream };
    SingleAutoFollowup singleAutoFollowup_=SingleAutoFollowup::None;
    bool liveWeightProbed_=false;
    // Bounded diagnostic read of the catalogued motor target. Its pair scope
    // is unknown, so it never supplies a displayed weight or control input.
    unsigned twinMotorTargetReads_=0,twinMotorTargetReplies_=0;
    std::optional<uint64_t> twinMotorTargetReadAt_;
    bool twinMotorTargetPending_=false;
    std::optional<int> twinMotorTargetMin_,twinMotorTargetMax_;
    // All displayed targets belong to one exact standalone loaded context.
    // A settings/core/topology transition cannot reuse an earlier reading.
    struct RuntimeTargetContext {
        int64_t motor,unit,base;
        bool operator==(const RuntimeTargetContext& other) const {
            return motor==other.motor && unit==other.unit && base==other.base;
        }
    };
    struct RuntimeTargetObservation {
        int tenthsLb;
        uint64_t at;
        RuntimeTargetContext context;
        uint64_t phaseRevision;
    };
    struct MotorTargetRequest { uint64_t at; RuntimeTargetContext context; uint64_t phaseRevision; };
    std::optional<RuntimeTargetObservation> runtimeTarget_,singleMotorTarget_;
    std::optional<Observed> standaloneForce_; // Measured display only, never motion/control evidence.
    uint64_t liveTargetPhaseRevision_=0;
    std::optional<MotorTargetRequest> singleMotorTargetPending_;
    std::optional<uint64_t> singleMotorTargetReadAt_;
    unsigned singleMotorTargetReads_=0,singleMotorTargetReplies_=0,singleMotorTargetUnanswered_=0;
    std::optional<int> singleMotorTargetLastValue_;
    std::optional<RuntimeTargetContext> runtimeTargetContext() const;
    bool runtimeTargetCurrent(const RuntimeTargetObservation&,const RuntimeTargetContext&,uint64_t maximumAgeMs) const;
    void clearStandaloneLiveReadings();
    void observeStandaloneForce(std::optional<int> tenthsLb);
    bool pollSingleMotorTarget();
    unsigned runtimeTargetFrames_=0;
    uint16_t runtimeTargetSource_=0;
    size_t runtimeTargetBytes_=0;
    bool runtimeTargetShapeValid_=false;
    unsigned diagnosticFrames_=0;
    unsigned diagnosticVersions_=0;
    bool connected_=false,accepted_=false,activated_=false,connectionFailure_=false;
    // Activation is a same-session status observation, separate from historical
    // coworker diagnostics. Unknown status cannot admit a load.
    bool activationKnown_=false;
    unsigned activationReadAttempts_=0;
    uint64_t activationReadAt_=0,activationStatusAt_=0;
    bool readOnlyProbe_=false; // Connection reset must preserve explicit probe intent.
    bool helloPrepared_=false,connectionClockPending_=false;
    bool bootstrapWriteJustCompleted_=false;
    std::optional<std::pair<uint16_t,int>> waitingWrite_;
    uint64_t waitingAt_=0;
    struct Write { uint16_t id; int value; int bytes; };
    std::deque<Write> writes_;
    std::optional<TrainingSettings> target_;
    uint64_t targetAt_=0, telemetryAt_=0;
    std::optional<int> deviceSet_, deviceRep_, completedSets_, completedReps_;
    struct TimedTwinCounters { TwinDisplayCounters value; uint64_t at; };
    std::optional<TimedTwinCounters> twinB4Counters_,twinAa81Counters_;
    std::optional<Observed> twinRepPhase_;
    std::optional<TwinWorkoutPhase> twinWorkoutPhase_;
    std::optional<uint64_t> twinIdleSince_;
    std::optional<uint64_t> twinAutoPresentationEpoch_;
    bool twinAutoFirstRepPending_=false;
    bool twinIdleSettingProbed_=false;
    struct TwinIdleSettingRequest { uint64_t at,epoch; };
    std::optional<TwinIdleSettingRequest> twinIdleSettingRequest_;
    std::optional<Observed> twinIdleSetting_;
    // Uninterpreted AA81 suffix for diagnostics only. Retained across unload.
    struct TwinAa81Tail { uint16_t set,rep,word; uint64_t at; };
    std::array<std::optional<TwinAa81Tail>,2> twinAa81Tails_{};
    struct TwinMeasuredForceContext {
        int64_t motor,unit,base;
        uint64_t topology;
        bool operator==(const TwinMeasuredForceContext& other) const {
            return motor==other.motor && unit==other.unit && base==other.base && topology==other.topology;
        }
    };
    struct TwinMeasuredForceObservation { int tenthsLb; uint64_t at; TwinMeasuredForceContext context; };
    std::optional<TwinMeasuredForceObservation> twinMeasuredForce_;
    std::optional<TwinMeasuredForceContext> twinMeasuredForceContext() const;
    void observeTwinMeasuredForce(int localTenthsLb,int peerTenthsLb);
    void clearTwinMeasuredForce();
    void clearTwinDisplayTelemetry();
    unsigned twinB4CounterFrames_=0,twinAa81Seen_=0,twinAa81Decoded_=0;
    size_t twinAa81LastBytes_=0;
    uint16_t twinAa81LastProtocol_=0;
    unsigned twinAa80Seen_=0,twinAa80Decoded_=0;
    size_t twinAa80LastBytes_=0;
    int twinAa80LastStatus_=-1;
    bool twinCounterContext() const;
    bool twinPresentationContext() const;
    void observeTwinAutoPresentation();
    bool pollTwinIdleSetting();
    const TimedTwinCounters* twinCountersForDisplay() const;
    std::optional<int> closedSet_;
    uint64_t setEndRevision_=0, setEndedAt_=0;
    std::optional<WeightUnit> intentUnit_;
    std::optional<int64_t> intentInterpretation_, intentMaximum_, intentDisplay_;
    uint64_t unitSwitchAt_=0;
    uint64_t motionAt_=0, motionRevision_=0, repAt_=0, repRevision_=0, telemetryLogAt_=0;
    int motionPosition_=0, motionVelocity_=0, motionForce_=0;
    int peerMotionVelocity_=0;
    bool pairedMotion_=false;
    bool pairedMotionUsableForEdit_=false;
    uint8_t motionPhase_=0;
    // AA82 phase 2 starts the return; it is not a completed repetition.
    struct PullMarker { int set; uint32_t rep; };
    std::optional<PullMarker> lastPullMarker_;
    struct ReturnBoundary { int set; uint32_t rep; bool sawReturn, adjacentPull; int64_t motor,unit,base; };
    std::optional<ReturnBoundary> pendingReturn_;
    bool completedRepWindow_=false;
    int completedRepPosition_=0;
    uint32_t completedRep_=0;
    std::optional<int> repSet_,boundarySet_; // Raw AA82 set retained for summary association only.
    bool intentLoaded_=false;
    std::optional<TrainingSettings> liveIntent_;
    std::optional<TrainingSettings> liveBefore_;
    std::optional<std::array<int64_t,2>> intentBaseAccessories_;
    std::optional<std::array<int64_t,2>> activeAccessoryAmounts() const;
    bool rawBaseWithAccessoriesFits(int pounds, const std::array<int64_t,2>& amounts) const;
    // Applies only to automatic base changes, through their first wire write.
    struct AutomaticWeightWindow { uint8_t phase; int set,rep,position; };
    std::optional<AutomaticWeightWindow> automaticWeightWindow_;
    bool automaticWeightWindowCurrent() const;
    void clearRepBoundary();
    std::optional<int> workoutStatus_;
    unsigned telemetryHeaders_=0, telemetrySetup_=0;
    std::array<bool,256> telemetryTypes_{};
    unsigned rawTelemetryHeaders_=0;
    bool telemetrySubscribed_=false, commandFailed_=false;
    bool entryHandled_=false, targetClockPending_=false;
    bool targetImmediate_=false;
    bool trainingSeen_=false,standaloneTrainingSeen_=false,twinReentryPending_=false,twinReentryAllowed_=false;
    std::optional<uint64_t> standaloneTwinJoinedAt_;
    struct WorkoutExitCheck { uint64_t startedAt,observedAt; unsigned topologyReads; };
    std::optional<WorkoutExitCheck> workoutExitCheck_;
    bool directIdleCurrent() const;
    bool directWorkoutCurrent() const;
    bool handleWorkoutExit();
    void pollWorkoutExit();
    std::optional<int64_t> fresh(uint16_t) const;
    std::optional<int64_t> freshMotorMode() const;
    std::optional<int64_t> freshDirectMotorMode() const;
    bool updateAllowsControls() const;
    const char* updateBlockReason() const;
    bool standalone() const;
    bool primaryTwinFresh() const;
    bool primaryRouteKnown() const;
    bool controlObservationsCurrent(bool loading=false) const;
    std::optional<int64_t> decodeMotorMode(int64_t) const;
    std::optional<int> encodedWeight(int ticks,bool baseWeight) const;
    int motorCommand(bool loaded) const;
    void invalidatePrimaryRoute(const char*);
    bool twinStatusFresh() const;
    CurrentTwinRole currentTwinRole() const;
    const char* readOnlyControlReason() const;
    void updateReadback();
    bool settingsReady() const;
    bool loadSafetyStatusSupported() const;
    bool autoLoadConfigurationReady() const;
    bool controlContextReady() const;
    bool liveWeightReady() const;
    bool pairedManualWeightReady() const;
    bool liveAccessoriesExpected() const;
    bool modifiersKnown() const;
    uint16_t percentParameter(bool magic) const;
    void prepareWrites(const TrainingSettings&);
    void cancelWrites(const char*);
    void pollState(size_t);
    bool enterTrainingOnConnect();
    void applyTelemetry(const Frame&);
    bool sendHello(bool preparing=false);
    bool send(uint8_t,const Bytes&,uint8_t sender=0xaa,uint8_t receiver=0x10,uint8_t type=0x04,bool preparingHello=false);
    bool read(std::initializer_list<uint16_t>);
    bool writeParameter(uint16_t,int,int);
    void apply(const Frame&);
    void updateReport();
};
}
