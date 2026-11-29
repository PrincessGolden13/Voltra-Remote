#include "UiController.h"
#include <cstring>
namespace voltra {
namespace {
constexpr char debugConsent[]="Wi-Fi connection required.\nSending disconnects Bluetooth from VOLTRA.";
bool savedWifiNeedsReconnect(const WifiSetupStatus& wifi) {
    return wifi.storageReady && wifi.saved && !wifi.setupActive && !wifi.connected && !wifi.connecting;
}
}

void UiController::openDebugDialog() {
    if(debugDialog_) return;
    if((rebuild_ ? next_ : page_)==Screen::DirectLoadConfirm) navigate(Screen::Main);
    if(debugHint_) lv_obj_add_flag(debugHint_,LV_OBJ_FLAG_HIDDEN);
    diagnostic("Debug report dialog opened");
    const auto phase=reports_ ? reports_->status().phase : ReportPhase::Idle;
    debugSubmitted_=debugDisconnectPending_ || phase==ReportPhase::Sending || phase==ReportPhase::Error ||
        (phase==ReportPhase::Queued && !app_.connected() && !app_.connecting());
    debugUnloadRequested_=false;editDirty_=returnAfterEdit_=false;
    if(restButton_) lv_obj_add_flag(restButton_,LV_OBJ_FLAG_HIDDEN);
    debugDialog_=lv_obj_create(lv_layer_top());
    lv_obj_set_size(debugDialog_,width_,height_);lv_obj_center(debugDialog_);
    lv_obj_set_style_bg_color(debugDialog_,lv_color_hex(0x04080b),0);
    lv_obj_set_style_bg_opa(debugDialog_,LV_OPA_COVER,0);
    lv_obj_set_style_border_width(debugDialog_,0,0);lv_obj_set_style_pad_all(debugDialog_,0,0);
    lv_obj_remove_flag(debugDialog_,LV_OBJ_FLAG_SCROLLABLE);
    label(debugDialog_,"DEBUG REPORT",width_*3/4,height_/6);
    debugText_=label(debugDialog_,debugConsent,width_*78/100,height_*31/100);
    lv_obj_set_height(debugText_,height_*20/100);
    lv_label_set_long_mode(debugText_,LV_LABEL_LONG_DOT);
    debugControlStatus_=label(debugDialog_,"",width_*76/100,height_*51/100);
    lv_obj_set_height(debugControlStatus_,height_/10);
    lv_label_set_long_mode(debugControlStatus_,LV_LABEL_LONG_DOT);
    auto make=[&](const char* title,int x,lv_event_cb_t callback) {
        auto* b=lv_button_create(debugDialog_);lv_obj_set_size(b,width_*28/100,height_/9);
        lv_obj_set_pos(b,x,height_*62/100);
        lv_obj_remove_flag(b,LV_OBJ_FLAG_SCROLLABLE);
        auto* t=label(b,title,width_/4,0);lv_obj_center(t);
        lv_obj_add_event_cb(b,callback,LV_EVENT_CLICKED,this);return b;
    };
    debugSend_=make("SEND",width_/5,[](lv_event_t* e) {
        auto* s=static_cast<UiController*>(lv_event_get_user_data(e));
        if(!s->touchMoved_ && !s->debugConsumed_) s->sendDebugReport();
    });
    debugSendLabel_=lv_obj_get_child(debugSend_,0);
    make("CLOSE",width_*53/100,[](lv_event_t* e) {
        auto* s=static_cast<UiController*>(lv_event_get_user_data(e));
        if(!s->touchMoved_ && !s->debugConsumed_) s->closeDebugDialog();
    });
    debugUnload_=lv_button_create(debugDialog_);
    lv_obj_set_size(debugUnload_,width_/2,height_*12/100);
    lv_obj_set_pos(debugUnload_,width_/4,height_*76/100);
    lv_obj_remove_flag(debugUnload_,LV_OBJ_FLAG_SCROLLABLE);
    auto* t=label(debugUnload_,"UNLOAD",width_*4/10,0);lv_obj_center(t);
    lv_obj_add_event_cb(debugUnload_,[](lv_event_t* e) {
        auto* s=static_cast<UiController*>(lv_event_get_user_data(e));
        // Unload acts on initial contact, even if drift or a lost release would
        // later cancel an ordinary click. A consumed debug hold cannot fire it.
        if(!s->debugConsumed_) s->unloadFromDebugDialog();
    },LV_EVENT_PRESSED,this);
    activityAt_=hardware_.nowMs();sleeping_=dimmed_=false;
    hardware_.setDisplayPower(false,false);
}
void UiController::sendDebugReport() {
    const auto status=reports_ ? reports_->status() : ReportStatus{};
    if(debugDisconnectPending_ || status.busy()) return;
    const auto retrySavedWifi=[this] {
        if(wifi_ && !app_.radioInUse() && !app_.pending() && (!updates_ || !updates_->status().busy()) &&
           savedWifiNeedsReconnect(wifi_->status())) wifi_->reconnectSaved();
    };
    if(debugSubmitted_ && status.phase==ReportPhase::Queued) {
        // The report is already saved and approved. Retry its saved network
        // directly, without another submission or a Bluetooth handoff.
        retrySavedWifi();
        return;
    }
    debugSubmitted_=true;
    if(!reports_) return; // Offline simulator must not disconnect or transmit.
    diagnostic("Debug report SEND requested");
    const auto events=EventLog::instance().snapshot();
    const auto context="firmware=" VOLTRA_VERSION " screen="+std::to_string(int(page_))+" "+app_.diagnosticState();
    std::vector<EventLog::Event> trace;
    for(auto& line:app_.bleTraceReport()) trace.push_back({hardware_.nowMs(),std::move(line)});
    std::vector<EventLog::Event> summaries{{hardware_.nowMs(),app_.connectionDiagnostic()}};
    if(!app_.dropDiagnostic().empty()) summaries.push_back({hardware_.nowMs(),app_.dropDiagnostic()});
    // A failed save leaves Bluetooth intact and the retry button available.
    if(reports_->submit(events,context,trace,summaries)) {
        debugDisconnectPending_=true;
        app_.setMaintenance(true);
        // The ordinary handoff resumes Wi-Fi after Bluetooth. When the radio
        // was already idle, SEND can also retry a previously failed join.
        retrySavedWifi();
    }
}
void UiController::unloadFromDebugDialog() {
    debugUnloadRequested_=true;
    diagnostic("Debug dialog unload action");
    app_.unload();
}
void UiController::closeDebugDialog() {
    if(debugDialog_) lv_obj_delete_async(debugDialog_);
    debugDialog_=debugText_=debugSend_=debugSendLabel_=debugUnload_=debugControlStatus_=nullptr;
    if(restButton_ && restNotice_) lv_obj_remove_flag(restButton_,LV_OBJ_FLAG_HIDDEN);
    lv_indev_wait_release(touch_);
}
void UiController::updateDebugDialog() {
    const auto now=touchEventAt_;
    const auto heldMs=now>=touchStartedAt_ ? now-touchStartedAt_ : 0;
    const bool counting=touchDown_ && !debugMoved_ && !wakeTouch_ && !debugConsumed_ && !debugDialog_ && heldMs>=debugHintMs;
    if(counting) {
        if(!debugHint_) {
            debugHint_=label(lv_layer_top(),"",width_*70/100,height_*82/100);
            lv_obj_set_style_bg_color(debugHint_,lv_color_hex(0x04080b),0);
            lv_obj_set_style_bg_opa(debugHint_,LV_OPA_COVER,0);
        }
        const std::string caption="Keep holding to send a debug log";
        if(caption!=lv_label_get_text(debugHint_)) lv_label_set_text(debugHint_,caption.c_str());
        lv_obj_remove_flag(debugHint_,LV_OBJ_FLAG_HIDDEN);
    } else if(debugHint_) lv_obj_add_flag(debugHint_,LV_OBJ_FLAG_HIDDEN);
    if(!debugDialog_) return;
    const bool connected=app_.connected();
    if(connected) lv_obj_remove_flag(debugUnload_,LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(debugUnload_,LV_OBJ_FLAG_HIDDEN);
    std::string controlStatus;
    if(debugUnloadRequested_) {
        if(!connected) controlStatus="Disconnected. Unload unconfirmed.";
        else if(app_.pending()) controlStatus="Waiting for VOLTRA to unload.";
        else {
            const auto r=app_.report();
            if(app_.fresh() && r.loadStateKnown && !r.loaded && !r.autoLoadArmed) controlStatus="VOLTRA reports unloaded.";
            else controlStatus=app_.message().empty() ? "Unload unconfirmed." : app_.message();
        }
    }
    if(controlStatus!=lv_label_get_text(debugControlStatus_)) lv_label_set_text(debugControlStatus_,controlStatus.c_str());
    const auto status=reports_ ? reports_->status() : ReportStatus{};
    const auto wifi=wifi_ ? wifi_->status() : WifiSetupStatus{};
    const bool wifiAvailableForReport=!app_.radioInUse() && !app_.pending() &&
        (!updates_ || !updates_->status().busy());
    if(!debugSubmitted_ && !debugDisconnectPending_) {
        const char* text=debugConsent;
        // Wi-Fi is deliberately paused while Bluetooth owns the radio. Only
        // describe that as a Wi-Fi problem after the radio is available.
        if(wifi_ && wifiAvailableForReport && !wifi.connected) {
            if(!wifi.storageReady) text="Saved Wi-Fi settings are unavailable.";
            else if(wifi.setupActive) text="Finish Wi-Fi setup to send.";
            else if(!wifi.saved) text="Wi-Fi is not set up.\nUse Settings to connect.";
            else if(wifi.connecting) text="Connecting to Wi-Fi.\nYou can save the report now.";
            else text="Wi-Fi is disconnected.\nYou can save the report now.";
        }
        if(std::strcmp(text,lv_label_get_text(debugText_))!=0) lv_label_set_text(debugText_,text);
        return;
    }
    const bool retryWifi=!debugDisconnectPending_ && status.phase==ReportPhase::Queued && wifi_ &&
        wifiAvailableForReport && savedWifiNeedsReconnect(wifi);
    if(retryWifi) {
        lv_label_set_text(debugSendLabel_,"RETRY WI-FI");
        lv_obj_remove_flag(debugSend_,LV_OBJ_FLAG_HIDDEN);
    } else if(debugDisconnectPending_ || !reports_ || status.phase==ReportPhase::Queued ||
              status.phase==ReportPhase::Sending || status.phase==ReportPhase::Sent)
        lv_obj_add_flag(debugSend_,LV_OBJ_FLAG_HIDDEN);
    else {
        lv_label_set_text(debugSendLabel_,"RETRY");
        lv_obj_remove_flag(debugSend_,LV_OBJ_FLAG_HIDDEN);
    }
    std::string text=reports_ ? status.message : "Report delivery is unavailable in Simulator.";
    if(debugDisconnectPending_) text="Report saved.\nWaiting for VOLTRA before sending.";
    else if(status.phase==ReportPhase::Queued && wifi_) {
        if(!wifi.storageReady) text="Report saved.\nSaved Wi-Fi settings are unavailable.";
        else if(wifi.setupActive) text="Report saved.\nFinish Wi-Fi setup to send.";
        else if(!wifi.saved) text="Report saved.\nSet up Wi-Fi in Settings to send.";
        else if(wifiAvailableForReport && wifi.connecting) text="Report saved.\nConnecting to Wi-Fi.";
        else if(retryWifi) text="Wi-Fi disconnected. Report saved.\nTry Wi-Fi again or restart the remote.";
        else if(!wifi.connected) text="Report saved. Waiting for Wi-Fi.";
    } else if(status.phase==ReportPhase::Sent) text="Report sent.\nCode: "+status.id;
    else if(status.phase==ReportPhase::Error && wifi_ && wifiAvailableForReport && !wifi.connected)
        text="Wi-Fi disconnected.\n"+status.message;
    if(text!=lv_label_get_text(debugText_)) lv_label_set_text(debugText_,text.c_str());
}
}
