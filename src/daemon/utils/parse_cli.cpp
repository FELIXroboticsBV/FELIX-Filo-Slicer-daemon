// Copyright (c) 2026 FELIX Robotics BV
// SPDX-License-Identifier: AGPL-3.0-or-later
//
// This file is part of the FELIX fork of OrcaSlicer.
// Licensed under the GNU Affero General Public License v3.0 or later.
// See the LICENSE file in the repository root for details.

#include "parse_cli.hpp"
#include "config.hpp"
#include "deps/CLI11.hpp"
#include <boost/log/trivial.hpp>
#include <exception>
#include <iostream>
#include "cstdint"
#include "version.hpp"

namespace felix_daemon::utils {

constexpr const char* api_info = R"(FELIX Slicing daemon - socket API

Genreal
  Connect to the local socket (see --socket-file). Every request is one line
  of JSON terminated by '\n'. Send the plain line "shutdown" to stop the daemon.

Request
  {"id": <int, optional>, "cmd": "<command>", "params": { ... }}

Response
  Carries the request id and a response code (ok, user_error, not_found, busy,
  server_error). On failure the body holds {"what": "<error message>"}.

Commands
  load_model          path, transform (optional 4x4 matrix)
  add_instance        model_key, transform (optional 4x4 matrix)
  set_transform       objects: [{model_key, instance_id, transform}, ...]
  remove_model        model_key
  remove_instance     model_key, instance_id
  set_printer         printer_key, nozzle_size (> 0)
  set_filament        filament_key, nozzle_key, extruder
  set_process         process_key
  slice               modelPath, outputPath
  clear_plate         -   clears the plate (usefull when client needs to reconnect)
  slice_status        -   returns state, percent, text, gcode_path or error
  get_state           -   returns printer, filaments, process, models, ...
  dump_request_cache  -   only with --allow-request-cache-dump
)";

struct b_daemon_start_flags
{
    bool allow_cache_dump;

    int to_int()
    {
        int result = 0;
        result |= allow_cache_dump ? daemon_start_flag_bits::allow_request_cache_dump : 0;
        return result;
    }
} tmp_flags;

CLI::App* set_up_cli(char** argv)
{
    static CLI::App
        app("Daemon application for leveraging orca`s slicing capabilities without being limited to their UI and rendering code",
            "FELIX Slicing daemon");

    int allow_request_cache_dump = 0;

    app.add_option("--socket-file, --sf", cfg.socketName, "path to the local unix socket used for communication");
    app.add_flag("--allow-request-cache-dump, --arcp", tmp_flags.allow_cache_dump, "allows to use `dump_request_cache` command");
    app.set_version_flag("--version, -v", DAEMON_VERSION);

    app.add_flag_callback(
        "--api-info, -i",
        [] {
            std::cout << api_info;
            throw CLI::Success();
        },
        "print the socket API documentation and exit");

    argv = app.ensure_utf8(argv);
    return &app;
}

int override_config(CLI::App* app, int argc, char** argv)
{
    try {
        app->parse(argc, argv);
        flags = tmp_flags.to_int();

    } catch (const CLI::CallForHelp& e) {
        app->exit(e);
        return 1;
    } catch (const CLI::CallForAllHelp& e) {
        app->exit(e);
        return 1;
    } catch (const CLI::CallForVersion& e) {
        app->exit(e);
        return 1;
    } catch (const CLI::Success&) {
        return 1;
    } catch (const CLI::ParseError& e) {
        return app->exit(e);
    }
    return 0;
}
} // namespace felix_daemon::utils
