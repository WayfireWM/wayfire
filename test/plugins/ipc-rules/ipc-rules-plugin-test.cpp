#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <wayfire/nonstd/json.hpp>

#include <filesystem>
#include <set>
#include <string>
#include <unistd.h>

#include "../../support/headless-core-harness.hpp"
#include "../../support/ipc-client.hpp"
#include "../../support/scoped-env.hpp"

TEST_CASE("window-rules/list-events lists the events window-rules/events/watch accepts")
{
    const auto ipc_path = (std::filesystem::temp_directory_path() /
        ("wayfire-ipc-rules-test-" + std::to_string(getpid()) + ".socket")).string();
    unlink(ipc_path.c_str());

    wf::test::scoped_env_t plugin_path{"WAYFIRE_PLUGIN_PATH", TEST_PLUGIN_PATH};
    wf::test::scoped_env_t ipc_socket{"_WAYFIRE_SOCKET", ipc_path};

    wf::test::headless_core_harness_t harness{
        "[core]\n"
        "plugins = ipc ipc-rules\n",
        true};

    REQUIRE(harness.run_until([&] { return std::filesystem::exists(ipc_path); }));

    wf::test::ipc_client_t client{ipc_path};
    auto response = wf::test::call_method(harness, client, "window-rules/list-events");
    REQUIRE(response.has_member("events"));
    REQUIRE(response["events"].is_array());

    std::set<std::string> events;
    for (size_t i = 0; i < response["events"].size(); i++)
    {
        events.insert(response["events"][i].as_string());
    }

    CHECK(events.count("view-mapped"));
    CHECK(events.count("view-pre-map"));
    CHECK(events.count("output-added"));
    CHECK(events.count("wset-workspace-changed"));

    wf::json_t watch;
    watch["events"] = response["events"];
    auto watch_response = wf::test::call_method(harness, client, "window-rules/events/watch", watch);
    CHECK_FALSE(watch_response.has_member("error"));
}
