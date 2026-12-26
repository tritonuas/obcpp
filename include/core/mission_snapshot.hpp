#ifndef INCLUDE_CORE_MISSION_SNAPSHOT_HPP_
#define INCLUDE_CORE_MISSION_SNAPSHOT_HPP_

#include "core/mission_state.hpp"
#include "nlohmann/json.hpp"

/**
 * TODO
 */
struct MissionSnapshot : jsonable {
    // Snapshot metadata
    int schema_version = 1;
    int run_id;          
    int snapshot_id;
    uint64_t timestamp;
    
    std::optional<std::string> restored_from;

    // MissionState attributes
    TickID curr_tick;
    MissionPath init_path;
    MissionPath next_waypoint_path;
    MissionPath coverage_path;
    MissionPath airdrop_path;
    int laps_remaining;
    MissionState::CVStatus cv_status = MissionState::CVStatus::None;
    bool mappingIsDone;

    nlohmann::json to_json();
};

/**
 * TODO
 */
MissionSnapshot convertStateToSnapshot(std::shared_ptr<MissionState> state);

MissionSnapshot fromJson(nlohmann::json snapshot_json);

#endif