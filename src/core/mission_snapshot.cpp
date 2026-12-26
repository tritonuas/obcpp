#include "core/mission_snapshot.hpp"

MissionSnapshot convertStateToSnapshot(std::shared_ptr<MissionState> state) {
    uint64_t timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    
    return MissionSnapshot{
        // run_id and snapshot_id are currently hardcoded since functionality not implemented yet
        .run_id = 1, 
        .snapshot_id = 1, 

        .timestamp = timestamp,
        .curr_tick = state->getTickID(),
        .init_path = state->getInitPath(),
        .next_waypoint_path = state->getNextWaypointPath(),
        .coverage_path = state->getCoveragePath(),
        .airdrop_path = state->getAirdropPath(),
        .laps_remaining = state->getLapsRemaining(),
        .cv_status = state->getCVStatus(),
        .mappingIsDone = state->getMappingIsDone()
    };

}

using json = nlohmann::json;
nlohmann::json MissionSnapshot::to_json() {
    json snapshot_json = {
        {"schema_version", schema_version},
        {"run_id", run_id},
        {"snapshot_id", snapshot_id},
        {"timestamp", timestamp},
        {"curr_tick", TICK_ID_TO_STR(curr_tick)},
        {"init_path", init_path.to_json()},
        {"next_waypoint_path", next_waypoint_path.to_json()},
        {"coverage_path", coverage_path.to_json()},
        {"airdrop_path", airdrop_path.to_json()},
        {"laps_remaining", laps_remaining},
        {"cv_status", cv_status},
        {"mappingIsDone", mappingIsDone}
    };

    // use null for missing value of restored_from
    if (restored_from.has_value()) {
        snapshot_json["restored_from"] = restored_from.value();
    } else {
        snapshot_json["restored_from"] = nullptr;
    }

    return snapshot_json;
}

MissionSnapshot fromJson(nlohmann::json snapshot_json) {
    // TODO: Implement
}