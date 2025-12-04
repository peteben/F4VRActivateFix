#include <stdio.h>

#define DLLEXPORT __declspec(dllexport)

static REL::Offset  TESFurniture_Activate(0x2fb550);

// Fix for ObjectReference.Activate not working in VR for workbenches.
// Vanilla code currently works only for P.A. stations.
// Fixes DankRafft's ECO in VR

void patch_FurnitureActivate() {
    if (REL::Module::IsVR()) {
        uint8_t patch_bytes[2] = { 0, 0x74 };
        logger::info("Patching for VR");

        /* Change from:	CMP byte ptr[RAX + 0x178], 0x8			// TESFurniture.wbData  (8 == Power Armor, 0 == not a workbench)
        *				JNZ LAB_1402fb96f
        * to:			CMP byte ptr [RAX + 0x178], 0			// 0 = none
        *				JZ  LAB_1402fb96f
        */

        REL::safe_write(TESFurniture_Activate.address() + 0x3ed, patch_bytes, sizeof(patch_bytes));
        }
    }



void init_log() {
    std::optional<std::filesystem::path> logpath = logger::log_directory();

    const char* plugin_name = "F4VRActivateFix";
    *logpath /= fmt::format(FMT_STRING("{}.log"), plugin_name);
    auto sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>(logpath->string(), true);

    auto log = std::make_shared<spdlog::logger>("global log"s, std::move(sink));

    log->set_level(spdlog::level::trace);
    log->flush_on(spdlog::level::trace);

    spdlog::set_default_logger(std::move(log));
    spdlog::set_pattern("[%T.%e] [%=5t] [%L] %v"s);
    }



extern "C" DLLEXPORT bool F4SEAPI F4SEPlugin_Query(const F4SE::QueryInterface* a_f4se, F4SE::PluginInfo* a_info) {
    a_info->infoVersion = F4SE::PluginInfo::kVersion;
    a_info->name = "F4VRActivateFix";
    a_info->version = 16;
    
    return true;
};

extern "C" DLLEXPORT bool F4SEAPI F4SEPlugin_Load(const F4SE::LoadInterface* a_f4se) {
    F4SE::Init(a_f4se);

    init_log();
        	
    logger::info("F4VRActivateFix loaded");
    patch_FurnitureActivate();
    return true;
};
