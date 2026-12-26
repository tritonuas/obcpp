#include <gtest/gtest.h>
#include "utilities/jsonable.hpp"
#include "utilities/datatypes.hpp"
#include "pathing/mission_path.hpp"
#include "core/mission_snapshot.hpp"
#include "core/mission_state.hpp"
#include "network/gcs.hpp"
#include "network/gcs_macros.hpp"
#include "network/gcs_routes.hpp"
#include "pathing/plotting.hpp"
#include "pathing/static.hpp"
#include "resources/json_snippets.hpp"
#include "ticks/mission_prep.hpp"
#include "ticks/mav_upload.hpp"
#include "ticks/path_gen.hpp"
#include "ticks/tick.hpp"
#include "utilities/http.hpp"
#include "handler_params.hpp"
#include "ticks/mission_done.hpp"

TEST(XYZCoordJSON, jsonable_test) {

    const double x = 1.0;
    const double y = 2.0;
    const double z = 3.0;

    XYZCoord xyz_coord_obj(x, y, z);

    json output = xyz_coord_obj.to_json();
    
    EXPECT_EQ(x, output["x"]);
    EXPECT_EQ(y, output["y"]);
    EXPECT_EQ(z, output["z"]);
}

TEST(jsonable_test, StaticPathingTest) {
    std::vector<GPSCoord> points = {
        makeGPSCoord(13.37, 6.9, 42.0), // random coordinates
        makeGPSCoord(38.31, -76.55, 67), // maryland
    };
    MissionPath path(MissionPath::Type::FORWARD, points);

    json output = path.to_json();
    EXPECT_EQ(MissionPath::Type::FORWARD, output["type"]);
    EXPECT_EQ(5, output["hover_wait_s"]);
    EXPECT_TRUE(output["points"].is_array());
    EXPECT_EQ(2, output["points"].size());
    EXPECT_EQ(3, output["points"][0].size());
    EXPECT_EQ(13.37, output["points"][0]["lat"]);
    EXPECT_EQ(6.9, output["points"][0]["lng"]);
    EXPECT_EQ(42.0, output["points"][0]["alt"]);
    EXPECT_EQ(38.31, output["points"][1]["lat"]);
    EXPECT_EQ(-76.55, output["points"][1]["lng"]);
    EXPECT_EQ(67, output["points"][1]["alt"]);
}

TEST(jsonable_test, SnapshotTest) {
    DECLARE_HANDLER_PARAMS(state, req, resp);

    std::vector<GPSCoord> points = {
        makeGPSCoord(1337.0, 69.0, 420.0), // random coordinates
        makeGPSCoord(38.31, -76.55, 67), // maryland
    };
    std::vector<GPSCoord> points2 = {
        makeGPSCoord(1.0, 2.0, 3.0)
    };
    std::vector<GPSCoord> points3 = {
        makeGPSCoord(4, 5, 6),
        makeGPSCoord(7, 8, 9)
    };
    std::vector<GPSCoord> points4 = {
        makeGPSCoord(1.0, 2.0, 3.0),
        makeGPSCoord(4, 5, 6),
        makeGPSCoord(7, 8, 9)
    };
    MissionPath path1(MissionPath::Type::FORWARD, points);
    MissionPath path2(MissionPath::Type::HOVER, points);
    MissionPath path3(MissionPath::Type::HOVER_AT_FINAL, points);
    MissionPath path4(MissionPath::Type::FORWARD, points);

    state->setTick(new MissionDoneTick(state));
    state->setInitPath(path1);
    state->setNextWaypointPath(path2);
    state->setCoveragePath(path3);
    state->setAirdropPath(path4);
    state->setCVStatus(MissionState::CVStatus::Validated);
    state->setMappingIsDone(true);
    state->setLapsRemaining(9001);

    MissionSnapshot snapshot = convertStateToSnapshot(state);

    json output = snapshot.to_json();

    std::cout << output << std::endl;

    EXPECT_EQ(13, output.size());
}

