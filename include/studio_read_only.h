/* SPDX-License-Identifier: MIT */
#pragma once

#include <zmk/studio/rpc.h>

/* ZMK v0.3.0: expose only queries; all mutations retain upstream permissions. */
#define STUDIO_READ_ONLY_keymap(request_id)                                                      \
    (zmk_keymap_Request_##request_id##_tag == zmk_keymap_Request_get_keymap_tag ||                  \
     zmk_keymap_Request_##request_id##_tag == zmk_keymap_Request_get_physical_layouts_tag ||        \
     zmk_keymap_Request_##request_id##_tag == zmk_keymap_Request_check_unsaved_changes_tag)

#define STUDIO_READ_ONLY_behaviors(request_id)                                                   \
    (zmk_behaviors_Request_##request_id##_tag ==                                                 \
         zmk_behaviors_Request_list_all_behaviors_tag ||                                         \
     zmk_behaviors_Request_##request_id##_tag == zmk_behaviors_Request_get_behavior_details_tag)

/* Match the upstream registration structure, without changing its RPC handlers. */
#undef ZMK_RPC_SUBSYSTEM_HANDLER
#define ZMK_RPC_SUBSYSTEM_HANDLER(prefix, request_id, _security)                                 \
    STRUCT_SECTION_ITERABLE(zmk_rpc_subsystem_handler,                                           \
                            prefix##_subsystem_handler_##request_id) = {                       \
        .func = request_id,                                                                    \
        .subsystem_choice = zmk_studio_Request_##prefix##_tag,                                   \
        .request_choice = zmk_##prefix##_Request_##request_id##_tag,                             \
        .security = STUDIO_READ_ONLY_##prefix(request_id) ? ZMK_STUDIO_RPC_HANDLER_UNSECURED      \
                                                        : (_security),                         \
    };
