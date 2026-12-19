ipc_rules_plugin_test = executable(
    'ipc-rules-plugin-test',
    'ipc-rules-plugin-test.cpp',
    # ipc-rules reads wf::version::*, which the wayfire executable defines.
    git_commit_info,
    git_branch_info,
    '../../support/headless-core-harness.cpp',
    '../../support/ipc-client.cpp',
    dependencies: [doctest, libwayfire],
    cpp_args: [
        '-DTEST_METADATA_DIR="' + meson.project_source_root() + '/metadata"',
        '-DTEST_DEFAULTS_INI="' + meson.project_source_root() + '/wayfire.ini"',
        '-DTEST_PLUGIN_PATH="' + meson.project_build_root() + '/plugins/ipc:' +
            meson.project_build_root() + '/plugins/ipc-rules"',
    ],
    install: false)

test('IPC rules plugin test', ipc_rules_plugin_test, depends: [ipc, ipc_rules_plugin])
