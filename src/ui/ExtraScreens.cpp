#include "StyleUpdates.h"
#include "UiController.h"
#include "UiActions.h"
#include <cstdio>
namespace voltra {
namespace {
constexpr uint32_t white = 0xf5f8ff, dim = 0x647384;
const char* themes[] = {"Red", "Green", "Blue", "Yellow", "Purple", "Pink", "Orange", "Teal", "Gray"};
std::string number(int index) { char b[8]; std::snprintf(b,sizeof(b),"P%02d",index+1); return b; }
void text(lv_obj_t* o,const std::string& s) { if(o && s != lv_label_get_text(o)) lv_label_set_text(o,s.c_str()); }
}
uint32_t UiController::accent() const {
    constexpr uint32_t colors[] = {0xff4949,0x48e092,0x479cff,0xffda45,0xad77ff,0xff75bf,0xffa04d,0x00d9e8,0xb9c5ce};
    return colors[config_.theme];
}
uint32_t UiController::limitAccent() const {
    // Paired high-contrast limit colors in the same order as the nine themes.
    constexpr uint32_t colors[] = {0x45e5ff,0xff79cb,0xffcb60,0xbf95ff,0x64efb5,0xb7ee64,0x65cfff,0xff8273,0xffffff};
    return colors[config_.theme];
}
bool UiController::saveConfiguration() {
    if (store_ && !store_->save(config_)) {text(message_,"Could not save settings");return false;}
    return true;
}
void UiController::setBleTrace(bool enabled) {
    bleTraceEnabled_=enabled;
    app_.setBleTraceEnabled(enabled);
}
void UiController::separator(int y,int inset) {
    auto* line = lv_obj_create(face_); lv_obj_remove_style_all(line);
    lv_obj_set_size(line,width_*(100-2*inset)/100,1); lv_obj_set_pos(line,width_*inset/100,height_*y/100);
    style::set_bg_color(line,lv_color_hex(accent()),0); style::set_bg_opa(line,90,0);
}
std::string UiController::presetSummary(const Preset& saved,bool multiline) const {
    const auto p=app_.presetForCurrentDevice(saved);
    const std::string magicUnit = p.magic.percent ? "%" : unitName(p.unit), eoUnit = p.eccentric.percent ? "%" : unitName(p.unit), gap = multiline ? "\n\n" : " ";
    std::string s = std::string(magicName(p.mode))+(p.magic.enabled ? " "+(p.magic.percent ? std::to_string(p.magic.value) : weightText(p.magic.value,p.unit))+magicUnit : " OFF");
    s += gap+"EO"+(p.eccentric.enabled ? " "+(p.eccentric.percent ? std::to_string(p.eccentric.value) : weightText(p.eccentric.value,p.unit))+eoUnit : " OFF");
    if (p.drops.enabled) s += gap+(p.drops.mode == DropMode::Stairs ? "Stairs "+weightText(p.drops.step,p.unit)+unitName(p.unit) :
        "RP "+std::to_string(p.drops.drops)+" / "+std::to_string(p.drops.percent)+"% / "+std::to_string(p.drops.holdSeconds)+"s");
    else if (multiline) s += gap+"Drops OFF";
    return s;
}
void UiController::buildExtra() {
    const auto* medium = width_ < 400 ? &lv_font_montserrat_14 : &lv_font_montserrat_18;
    const auto* heading = width_ < 400 ? &lv_font_montserrat_18 : &lv_font_montserrat_28;
    auto action = [&](const std::string& name,int x,int y,int w,int h,int id) {
        auto* b=button(face_,name,width_*x/100,height_*y/100,width_*w/100,height_*h/100,id);
        glow(b,accent(),true); return b;
    };
    if(page_==Screen::DirectLoadConfirm) {
        const auto r=app_.report();
        label(face_,"Cable is extended",width_*76/100,height_*29/100,heading);
        label(face_,weightText(r.settings.weight,r.unit)+" "+unitName(r.unit),width_*68/100,height_*43/100,heading);
        action("Cancel",14,63,32,11,CancelDirectLoad);
        action("Load Weight",49,63,37,11,ConfirmDirectLoad);
        return;
    }
    if(page_==Screen::ControlNotice) {
        label(face_,"LOAD REQUEST BLOCKED",width_*80/100,height_*20/100,heading);
        label(face_,app_.loadRefusalMessage(),width_*74/100,height_*33/100,medium);
        action("Send debug log",20,56,60,11,SendDebugLog);
        action("BACK",20,70,28,11,DismissControl);
        action("UNLOAD",52,70,28,11,Unload);
        return;
    }
    if(page_==Screen::ConnectionNotice) {
        const bool sessionEnded=app_.establishedConnectionEnded();
        const bool adviseBluetooth=!sessionEnded && app_.suggestDisconnectOtherBluetooth();
        label(face_,adviseBluetooth ? "CONNECTION FAILED" : "CONNECTION ENDED",width_*76/100,height_*22/100,heading);
        auto* reason=label(face_,sessionEnded ? app_.connectionEndNotice() : app_.message(),
            width_*74/100,height_*(adviseBluetooth ? 32 : 38)/100,medium);
        lv_obj_set_height(reason,height_*(adviseBluetooth ? 13 : 18)/100);lv_label_set_long_mode(reason,LV_LABEL_LONG_DOT);
        if(adviseBluetooth) {
            label(face_,"Disconnect phones and other Bluetooth controllers from the VOLTRAs, then try again.",
                width_*76/100,height_*46/100,medium);
        }
        if(!sessionEnded) action("Send debug log",20,adviseBluetooth ? 62 : 58,60,11,SendDebugLog);
        const int buttonY=sessionEnded ? 65 : 74;
        if(app_.canRetrySelection()) {
            action("Retry",20,buttonY,28,12,RetryConnection);
            action("Back",52,buttonY,28,12,DismissConnection);
        } else action("Back",33,buttonY,34,12,DismissConnection);
        return;
    }
    if (page_ == Screen::ForgetDevice) {
        label(face_,"REMOVE VOLTRA?",width_*76/100,height_*22/100,heading);
        auto* name = label(face_,forgetName_,width_*72/100,height_*35/100,heading);
        lv_label_set_long_mode(name,LV_LABEL_LONG_DOT);
        label(face_,"Remove from remote memory?\nAn available VOLTRA can still\nbe discovered and added again.",width_*76/100,height_*47/100,medium);
        action("CANCEL",17,69,31,11,CancelForget);
        action("REMOVE",52,69,31,11,ConfirmForget);
        message_=label(face_,"",width_*70/100,height_*84/100);
        return;
    }
    if(page_ == Screen::PresetNotice) {
        label(face_,"PRESET UNAVAILABLE",width_*76/100,height_*22/100,heading);
        label(face_,presetNotice_,width_*72/100,height_*38/100,medium);
        action("OK",33,64,34,12,CancelRecipe);
        message_=label(face_,"",width_*74/100,height_*81/100); bind(message_,Unload);
        return;
    }
    if (page_ == Screen::Live) {
        title_ = label(face_,app_.name(),width_*70/100,height_*13/100,heading); bind(title_,BackDevices); lv_label_set_long_mode(title_,LV_LABEL_LONG_DOT);
        // This compact legend must fit above the existing feedback row.
        status_ = label(face_,"",width_*60/100,height_*21/100,
            width_ < 400 ? &lv_font_montserrat_12 : &lv_font_montserrat_14);
        start_ = label(face_,"",width_*65/100,height_*31/100,heading);
        center_ = lv_obj_create(face_); lv_obj_remove_style_all(center_);
        lv_obj_set_size(center_,width_*76/100,height_*28/100); lv_obj_set_pos(center_,width_*12/100,height_*38/100); bind(center_,Weight);
        lv_obj_add_flag(center_,LV_OBJ_FLAG_OVERFLOW_VISIBLE);
        weight_ = label(center_,"",width_*70/100,height_*5/100,&lv_font_montserrat_48);
        lv_obj_set_style_transform_pivot_x(weight_,width_*35/100,0);
        lv_obj_set_style_transform_pivot_y(weight_,24,0);
        lv_obj_set_style_transform_scale(weight_,width_*600/480,0);
        nextWeight_ = label(face_,"",width_*68/100,height_*61/100,heading);
        // Outside the primary weight touch rectangle, inside the round edge.
        // Decreasing LVGL bar value lowers the top of its vertical indicator.
        holdBar_=lv_bar_create(face_);lv_obj_remove_style_all(holdBar_);
        lv_obj_remove_flag(holdBar_,LV_OBJ_FLAG_CLICKABLE);
        lv_obj_remove_flag(holdBar_,LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_size(holdBar_,std::max(6,int(width_*3/100)),height_*26/100);
        lv_obj_set_pos(holdBar_,width_*90/100,height_*37/100);
        lv_obj_set_style_radius(holdBar_,LV_RADIUS_CIRCLE,LV_PART_MAIN);
        lv_obj_set_style_radius(holdBar_,LV_RADIUS_CIRCLE,LV_PART_INDICATOR);
        style::set_bg_color(holdBar_,lv_color_hex(0x25313d),LV_PART_MAIN);
        style::set_bg_opa(holdBar_,LV_OPA_COVER,LV_PART_MAIN);
        style::set_bg_color(holdBar_,lv_color_hex(accent()),LV_PART_INDICATOR);
        style::set_bg_opa(holdBar_,LV_OPA_COVER,LV_PART_INDICATOR);
        lv_bar_set_range(holdBar_,0,1000);lv_obj_add_flag(holdBar_,LV_OBJ_FLAG_HIDDEN);
        const auto d=app_.drops();
        const int count=d.enabled && d.mode == DropMode::RestPause ? 3 : 2;
        const char* captions[]={"SET","REP","DROPS"};
        for(int i=0;i<count;++i) {
            const int x=width_*(16+i*68/count)/100, w=width_*68/(100*count);
            auto* caption=label(face_,captions[i],w,height_*72/100,medium);
            style::set_align(caption,LV_ALIGN_TOP_LEFT); lv_obj_set_x(caption,x);
            liveValues_[i]=label(face_,"",w,height_*77/100,width_ < 400 ? &lv_font_montserrat_28 : &lv_font_montserrat_36);
            style::set_align(liveValues_[i],LV_ALIGN_TOP_LEFT); lv_obj_set_x(liveValues_[i],x);
        }
        separator(69,13); separator(87,22);
        message_ = label(face_,"",width_*76/100,height_*26/100);
        return;
    }
    if (page_ == Screen::Presets || page_ == Screen::SavePreset || page_ == Screen::OverridePreset) {
        label(face_,page_ == Screen::OverridePreset ? "OVERRIDE "+number(presetIndex_)+"?" : "PRESETS",width_*64/100,height_*12/100,heading);
        action(LV_SYMBOL_LEFT,76,19,10,10,CancelRecipe);
        if (page_ == Screen::Presets) {
            const bool isNew = presetIndex_ == int(config_.presets.size());
            auto* selected=disc(face_,width_*31/100,height_*33/100,width_*38/100,accent(),true); bind(selected,ChoosePreset);
            label(selected,number(presetIndex_),width_*36/100,width_*9/100,&lv_font_montserrat_36);
            label(selected,isNew ? "NEW" : presetSummary(config_.presets[presetIndex_]),width_*32/100,width_*22/100);
            for (int side : {-1,1}) {
                int index = presetIndex_+side;
                if (index < 0 || index > std::min(98,int(config_.presets.size()))) continue;
                const int x=side < 0 ? 5 : 73;
                auto* neighbor=disc(face_,width_*x/100,height_*42/100,width_*22/100,accent(),false);
                bind(neighbor,side < 0 ? PrevPreset : NextPreset);
                label(neighbor,number(index),width_*21/100,width_*5/100,heading);
                label(neighbor,index == int(config_.presets.size()) ? "NEW" : "",width_*21/100,width_*13/100);
            }
            label(face_,"Tap to apply  /  Hold to override",width_*75/100,height_*79/100);
        } else if (page_ == Screen::SavePreset) {
            auto* selected=disc(face_,width_*32/100,height_*25/100,width_*36/100,accent(),true);
            label(selected,number(presetIndex_),width_*34/100,width_*7/100,&lv_font_montserrat_36);
            label(selected,"NEW",width_*34/100,width_*21/100,heading);
            label(face_,presetSummary(saveDraft_),width_*76/100,height_*63/100,medium);
            action(LV_SYMBOL_SAVE "  SAVE",33,75,34,12,SaveRecipe);
        } else {
            separator(28,17);
            label(face_,"OLD                 NEW",width_*70/100,height_*31/100,heading);
            auto* old=label(face_,presetSummary(config_.presets[presetIndex_],true),width_*32/100,height_*41/100,medium);
            style::set_align(old,LV_ALIGN_TOP_LEFT); lv_obj_set_x(old,width_*15/100);
            auto* fresh=label(face_,presetSummary(saveDraft_,true),width_*32/100,height_*41/100,medium);
            style::set_align(fresh,LV_ALIGN_TOP_LEFT); lv_obj_set_x(fresh,width_*54/100);
            action("SAVE",18,77,29,10,SaveRecipe); action("CANCEL",51,77,32,10,CancelRecipe);
        }
        message_=label(face_,"",width_*75/100,height_*87/100); bind(message_,Unload); lv_obj_set_ext_click_area(message_,height_/50);
        return;
    }
    label(face_,page_ == Screen::Settings ? "SETTINGS" : page_ == Screen::Reset ? "FACTORY RESET?" :
        page_ == Screen::Wifi ? "WI-FI" : page_ == Screen::Updates ? "UPDATES" : "ABOUT",width_*70/100,height_*12/100,heading);
    auto* back=action(LV_SYMBOL_LEFT,77,19,10,10,CloseSettings);
    if(page_==Screen::Wifi) wifiBack_=back;
    if (page_ == Screen::Settings) {
        const char* names[]={"Theme", "Rest alert", "Dim", "Sleep"};
        for(int i=0;i<4;++i) {
            auto* b=action(names[i],25,24+i*8,50,7,ThemeField+i); settingsValues_[i]=lv_obj_get_child(b,0);
        }
        loadedAdjustmentButton_=action("",18,56,64,8,ToggleLoadedAdjustment);
        style::set_text_font(lv_obj_get_child(loadedAdjustmentButton_,0),medium,0);
        action("Send log",19,65,29,8,SendDebugLog);
        bleTraceButton_=action("",51,65,30,8,ToggleBleTrace);
        action("Wi-Fi",16,74,31,8,OpenWifi); action("Updates",53,74,31,8,OpenUpdates);
        action("About",24,83,24,8,OpenAbout); action("Reset",52,83,24,8,OpenReset);
    } else if(page_ == Screen::Reset) {
        label(face_,"Erase themes, preferences\nand saved presets?\nRecent devices are kept.",width_*73/100,height_*36/100,medium);
        action("CANCEL",26,62,48,12,CloseSettings);
        auto* erase=action("Erase remote settings",27,79,46,8,ConfirmReset); glow(erase,accent(),false);
    } else if(page_ == Screen::Wifi) {
        wifiBody_=label(face_,"",width_*76/100,height_*28/100,medium);
        if(wifi_) {
            wifiButton_=action("SET UP WI-FI",23,78,54,10,WifiSetupToggle);
            wifiReset_=action("RESET WI-FI",23,78,54,10,ResetWifi);
            lv_obj_add_flag(wifiReset_,LV_OBJ_FLAG_HIDDEN);
        }
        status_=label(face_,"",width_*78/100,height_*69/100);
    } else if(page_==Screen::Updates) {
        updateBody_=label(face_,"",width_*74/100,height_*42/100,medium);
        if(updates_) updateInstall_=action("INSTALL & UPDATE",19,72,62,11,InstallUpdate);
    } else {
        std::string body = std::string("VOLTRA Remote " VOLTRA_VERSION "\n")+(runtime_ && !runtime_->simulated() ? "Normal / Bluetooth" : "Simulator")+"\n" __DATE__ "\n\n"+std::to_string(width_)+" x "+std::to_string(height_)+"\nShared LVGL application";
        label(face_,body,width_*74/100,height_*33/100,medium);
    }
    message_=label(face_,"",width_*75/100,height_*(page_==Screen::Updates ? 60 : 88)/100);
}
void UiController::updateExtra() {
    const auto r=app_.report();
    if(page_==Screen::Updates) {
        if(!updates_) text(updateBody_,"Wireless updates are available\nin Normal mode");
        else {
            const auto u=updates_->status();
            const bool available=u.phase==UpdatePhase::Available && !updateCheckPending_ && updateCheckMessage_.empty();
            auto body=updateCheckMessage_;
            if(body.empty()) {
                if(u.phase==UpdatePhase::Current) body="Up to date";
                else if(available) body="Update available"+(u.version.empty() ? "" : "\n"+u.version);
                else if(u.phase==UpdatePhase::Checking) body="Checking for updates...";
                else body=u.message;
                if(u.phase==UpdatePhase::Installing) body+="\n"+std::to_string(u.percent)+"%";
            }
            text(updateBody_,body);
            if(available) lv_obj_remove_flag(updateInstall_,LV_OBJ_FLAG_HIDDEN);
            else lv_obj_add_flag(updateInstall_,LV_OBJ_FLAG_HIDDEN);
        }
    }
    if(page_==Screen::Wifi) {
        if(!wifi_) text(wifiBody_,"Phone setup is available\nin Normal mode on\nthe physical remote.");
        else {
            const auto w=wifi_->status();
            const bool complete=wifiConfiguring_ && w.setupComplete;
            const bool overview=!wifiConfiguring_ && w.storageReady && (w.saved || w.connected);
            const bool radioBusy=app_.connected() || app_.connecting();
            if(radioBusy) lv_obj_add_state(wifiReset_,LV_STATE_DISABLED);
            else lv_obj_remove_state(wifiReset_,LV_STATE_DISABLED);
            if(radioBusy && w.storageReady && !complete && !w.setupActive) lv_obj_add_state(wifiButton_,LV_STATE_DISABLED);
            else lv_obj_remove_state(wifiButton_,LV_STATE_DISABLED);
            if(complete || !w.storageReady) lv_obj_add_flag(wifiBack_,LV_OBJ_FLAG_HIDDEN);
            else lv_obj_remove_flag(wifiBack_,LV_OBJ_FLAG_HIDDEN);
            if(overview) {
                lv_obj_remove_flag(wifiReset_,LV_OBJ_FLAG_HIDDEN);
                lv_obj_add_flag(wifiButton_,LV_OBJ_FLAG_HIDDEN);
            } else {
                lv_obj_add_flag(wifiReset_,LV_OBJ_FLAG_HIDDEN);
                lv_obj_remove_flag(wifiButton_,LV_OBJ_FLAG_HIDDEN);
            }
            std::string check;
            switch(w.connectionCheck) {
                case WifiConnectionCheck::Waiting:check="Waiting for Wi-Fi to test";break;
                case WifiConnectionCheck::Checking:check="Testing Internet...\nPinging 8.8.8.8";break;
                case WifiConnectionCheck::Reachable:
                    check="Internet reachable\n8.8.8.8 replied"+(w.pingMs>=0 ? " in "+std::to_string(w.pingMs)+" ms" : "");break;
                case WifiConnectionCheck::NoReply:check="Internet not confirmed\nNo reply from 8.8.8.8";break;
                case WifiConnectionCheck::Error:check="Internet not confirmed\nPing test failed";break;
                case WifiConnectionCheck::Unavailable:check="Connection test unavailable";break;
                default:check="Internet not tested";break;
            }
            text(wifiBody_,!w.storageReady ? "Saved settings unavailable.\nExisting data has been kept.\n\nRestart the remote to retry.\nFirmware updates are blocked." :
                complete ? "Wi-Fi settings saved.\n"+w.network+(w.connected ? "\n\nConnected\n"+w.address : "\n\nWaiting to reconnect") :
                overview ? (w.connected ? "Connected to\n" : "Saved Wi-Fi\n")+w.network+
                    (w.connected ? "\n\n" : "\nNot connected\n\n")+check :
                w.setupActive ? "Join on your phone:\n"+w.setupNetwork+"\nNo password\n\nOpen 192.168.4.1\nChoose your home Wi-Fi" :
                w.connected ? "Connected to\n"+w.network+"\n\n"+w.address :
                w.saved ? "Saved Wi-Fi\n"+w.network+"\n\nUse your phone to change\nthis remote's network." :
                    "Use your phone to connect\nthis remote to Wi-Fi.\n\nChoose a 2.4 GHz network.\nCredentials stay on the remote.");
            text(status_,w.message);
            text(lv_obj_get_child(wifiButton_,0),complete || !w.storageReady ? "OK" :
                w.setupActive ? "CANCEL" : w.saved ? "CHANGE NETWORK" : "SET UP WI-FI");
        }
    }
    if(page_ == Screen::Live) {
        const auto d=app_.drops();
        const bool twin=r.twin || r.twinDetected;
        const bool twinPresentation=twin && r.twinKnown && r.currentTwinRole==CurrentTwinRole::Master &&
            app_.connected() && app_.selectionReady() && app_.twinFresh() && r.twinWorkoutPresentationReady;
        text(title_,twin ? deviceNames(app_.name(),r.twinPeerName) : app_.name());
        const bool known=app_.fresh() && r.telemetryValid;
        const auto now=hardware_.nowMs();
        const bool liveWeightFresh=app_.fresh() && app_.readbackFresh() && r.loadStateKnown &&
            r.loaded && !r.autoLoadArmed && !r.twin && !r.twinDetected && r.twinKnown &&
            r.liveTargetTenthsLb && *r.liveTargetTenthsLb>=0 && *r.liveTargetTenthsLb<=10000 &&
            now>=r.liveTargetAtMs && now-r.liveTargetAtMs<=liveTargetDisplayMs;
        const bool forceContext=app_.connected() && app_.selectionReady() && app_.readbackFresh() &&
            (twin ? twinPresentation : app_.fresh() && r.twinKnown && r.loadStateKnown && r.loaded && !r.autoLoadArmed);
        const bool measuredForce=!liveWeightFresh && forceContext && r.liveForceTenthsLb &&
            *r.liveForceTenthsLb>=0 && *r.liveForceTenthsLb<=maximumCableForceTenthsLb &&
            now>=r.liveForceAtMs && now-r.liveForceAtMs<=liveForceFreshMs;
        const bool liveReadoutFresh=liveWeightFresh || measuredForce;
        // A valid standalone target keeps its existing continuity policy.
        // Otherwise show the actual measured sample, explicitly labeled FORCE;
        // no base, curve, movement or locally interpolated value is substituted.
        const int readoutTenths=liveWeightFresh ? *r.liveTargetTenthsLb : measuredForce ? *r.liveForceTenthsLb : 0;
        const int readoutTicks=int(std::lround(convertedWeightTicks(readoutTenths,WeightUnit::Pounds,r.unit)/10.0));
        largeValue(liveReadoutFresh ? weightText(readoutTicks,r.unit) : "--");
        const auto selectedWeight=app_.weightPreview();
        text(start_,!app_.readbackFresh() ? "" : selectedWeight ?
            "SET "+weightText(*selectedWeight,r.unit)+" "+unitName(r.unit) :
            d.enabled ? "START "+weightText(app_.startingWeight(),r.unit) :
            "BASE "+weightText(r.settings.weight,r.unit)+" "+unitName(r.unit));
        int next=d.mode == DropMode::Stairs ? nextStairWeight(r,d.step) : nextRestPauseWeight(r,d.percent);
        if(d.mode == DropMode::RestPause && app_.dropsCompleted() >= d.drops) next=r.settings.weight;
        const bool atFloor=known && r.minWeight>0 && r.settings.weight<=r.minWeight &&
            (d.mode==DropMode::Stairs ? d.step<0 : d.percent>0);
        text(nextWeight_,d.enabled ? atFloor ? "MIN "+weightText(r.minWeight,r.unit)+" "+unitName(r.unit) :
            "NEXT "+(known ? weightText(next,r.unit) : "--") : std::string(measuredForce ? "FORCE " : "LIVE ")+unitName(r.unit));
        const bool dropCue=known && now<dropCueUntil_ && app_.confirmedDropWeight();
        if(dropCue) text(nextWeight_,"TARGET "+weightText(*app_.confirmedDropWeight(),r.unit)+" "+unitName(r.unit));
        // NEXT or a still-visible TARGET cue may occupy the weight caption
        // even after the recipe is disabled. Keep FORCE identifiable there too.
        text(status_,measuredForce && (d.enabled || dropCue) ? std::string("FORCE ")+unitName(r.unit) : "");
        // A confirmed target cue belongs to TARGET, not the actual load number:
        // the target acknowledgement does not prove cable resistance changed.
        style::set_text_color(weight_,lv_color_hex(liveReadoutFresh ? white : dim),0);
        style::set_text_color(nextWeight_,lv_color_hex(dropCue ? accent() : 0xf5f8ff),0);
        const auto counters=app_.displayCounters();
        text(liveValues_[0],counters.set ? std::to_string(*counters.set) : "--");
        text(liveValues_[1],counters.rep ? std::to_string(*counters.rep) : "--");
        text(liveValues_[2],known ? std::to_string(app_.dropsCompleted())+"/"+std::to_string(d.drops) : "--");
        const auto control=controlFeedback();
        const auto feedback=app_.dropPending() && control.empty() ? std::string("Setting drop...") : control;
        text(message_,!app_.fresh() && !twinPresentation ? "State unavailable" :
            r.loadStateKnown && r.autoLoadArmed && feedback.empty() ? "Auto Load / tap to cancel" :
            twin ? feedback :
            !liveReadoutFresh ? (feedback.empty() ? "Waiting for live load" : feedback) :
            !known && !autoLiveAwaitingSet_ && feedback.empty() ? "Rep data unavailable" : feedback);
        const auto remaining=app_.restPauseRemainingPermille();
        if(remaining) {
            lv_bar_set_value(holdBar_,*remaining,LV_ANIM_OFF);
            lv_obj_remove_flag(holdBar_,LV_OBJ_FLAG_HIDDEN);
        } else lv_obj_add_flag(holdBar_,LV_OBJ_FLAG_HIDDEN);
    }
    if(page_ == Screen::PresetNotice || page_ == Screen::Presets || page_ == Screen::SavePreset || page_ == Screen::OverridePreset) {
        text(message_,r.loaded || r.autoLoadArmed || !app_.fresh() ? "Tap here to unload / cancel" : app_.message());
    }
    if(page_ == Screen::Settings) {
        const auto mins=[](int n){ return n ? std::to_string(n)+" min" : "Never"; };
        text(settingsValues_[0],"Theme    "+std::string(themes[config_.theme]));
        text(settingsValues_[1],"Rest alert    "+(config_.restAlertSeconds ? std::to_string(config_.restAlertSeconds/60)+":"+
            (config_.restAlertSeconds%60 < 10 ? "0" : "")+std::to_string(config_.restAlertSeconds%60) : "Off"));
        text(settingsValues_[2],"Dim    "+mins(config_.dimMinutes)); text(settingsValues_[3],"Sleep    "+mins(config_.sleepMinutes));
        for(int i=0;i<4;++i) style::set_text_color(settingsValues_[i],lv_color_hex(i==settingsField_ ? white : dim),0);
        text(lv_obj_get_child(bleTraceButton_,0),bleTraceEnabled_ ? "BLE trace On" : "BLE trace Off");
        glow(bleTraceButton_,accent(),bleTraceEnabled_);
        text(lv_obj_get_child(loadedAdjustmentButton_,0),config_.loadedWeightAdjustment ?
            "Adjust while loaded  On" : "Adjust while loaded  Off");
        glow(loadedAdjustmentButton_,accent(),config_.loadedWeightAdjustment);
    }
}
}
