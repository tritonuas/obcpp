#ifndef INCLUDE_TICKS_IDS_HPP_
#define INCLUDE_TICKS_IDS_HPP_

#include <unordered_map>

enum class TickID {
    MissionPrep,
    PathGen,
    PathValidate,
    MavUpload,
    Takeoff,
    FlyWaypoints,
    FlySearch,
    CVLoiter,
    AirdropPrep,
    AirdropApproach,
    ManualLanding,
    AutoLanding,
    MissionDone,
    ActiveTakeoff,
    WaitForTakeoff,
    Refueling,
    INVALID = -1,
};

#define _SET_TICK_ID_MAPPING(id) \
    case TickID::id: return #id

constexpr const char* TICK_ID_TO_STR(TickID id) {
    switch (id) {
        _SET_TICK_ID_MAPPING(MissionPrep);
        _SET_TICK_ID_MAPPING(PathGen);
        _SET_TICK_ID_MAPPING(PathValidate);
        _SET_TICK_ID_MAPPING(MavUpload);
        _SET_TICK_ID_MAPPING(Takeoff);
        _SET_TICK_ID_MAPPING(FlyWaypoints);
        _SET_TICK_ID_MAPPING(FlySearch);
        _SET_TICK_ID_MAPPING(CVLoiter);
        _SET_TICK_ID_MAPPING(AirdropPrep);
        _SET_TICK_ID_MAPPING(AirdropApproach);
        _SET_TICK_ID_MAPPING(ManualLanding);
        _SET_TICK_ID_MAPPING(AutoLanding);
        _SET_TICK_ID_MAPPING(MissionDone);
        _SET_TICK_ID_MAPPING(ActiveTakeoff);
        _SET_TICK_ID_MAPPING(WaitForTakeoff);
        _SET_TICK_ID_MAPPING(Refueling);
        default: return "Unknown TickID";
    }
}

# define _SET_MAPPING_TICK_ID(id) \
    if (str == #id) return TickID::id; else

inline TickID STR_TO_TICK_ID(std::string str) {
    _SET_MAPPING_TICK_ID(MissionPrep);
    _SET_MAPPING_TICK_ID(PathGen);
    _SET_MAPPING_TICK_ID(PathValidate);
    _SET_MAPPING_TICK_ID(MavUpload);
    _SET_MAPPING_TICK_ID(Takeoff);
    _SET_MAPPING_TICK_ID(FlyWaypoints);
    _SET_MAPPING_TICK_ID(FlySearch);
    _SET_MAPPING_TICK_ID(CVLoiter);
    _SET_MAPPING_TICK_ID(AirdropPrep);
    _SET_MAPPING_TICK_ID(AirdropApproach);
    _SET_MAPPING_TICK_ID(ManualLanding);
    _SET_MAPPING_TICK_ID(AutoLanding);
    _SET_MAPPING_TICK_ID(MissionDone);
    _SET_MAPPING_TICK_ID(ActiveTakeoff);
    _SET_MAPPING_TICK_ID(WaitForTakeoff);
    _SET_MAPPING_TICK_ID(Refueling);
    return TickID::INVALID;
}

#endif  // INCLUDE_TICKS_IDS_HPP_
