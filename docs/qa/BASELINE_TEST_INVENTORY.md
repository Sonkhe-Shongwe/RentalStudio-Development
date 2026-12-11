# Baseline native test inventory

Source d5ea4073a0ed9483f918617b7055642f7c7a57ff. [Run 48740332013](https://github.com/Sonkhe-Shongwe/RentalStudio-Development/actions/runs/48740332013). Job logs 149830716930 (Linux GCC), 149830717345 (Windows MSVC), Qt 6.8.3. Extracted 150 distinct passing CTest names from each and verified identical sets. No new execution. Screenshot verification 8/OS and relocated Windows 8 checks are separate from CTest. Clean offline machine acceptance pending.

| # | CTest name | Family | Linux | Windows |
|---:|---|---|---|---|
| 1 | `vehicle_rental_domain` | Domain / Widgets / services | PASS | PASS |
| 2 | `vehicle_rental_gui_lifecycle` | Domain / Widgets / services | PASS | PASS |
| 3 | `vehicle_rental_p3_fleet_read` | Domain / Widgets / services | PASS | PASS |
| 4 | `vehicle_rental_p3_quote` | Domain / Widgets / services | PASS | PASS |
| 5 | `vehicle_rental_p3_confirm` | Domain / Widgets / services | PASS | PASS |
| 6 | `vehicle_rental_p3_rental_read` | Domain / Widgets / services | PASS | PASS |
| 7 | `vehicle_rental_p3_rental_model` | Domain / Widgets / services | PASS | PASS |
| 8 | `vehicle_rental_p3_rental_filter` | Domain / Widgets / services | PASS | PASS |
| 9 | `vehicle_rental_p3_return_controller` | Domain / Widgets / services | PASS | PASS |
| 10 | `vehicle_rental_p3_booking_controller` | Domain / Widgets / services | PASS | PASS |
| 11 | `vehicle_rental_p3_archive_controller` | Domain / Widgets / services | PASS | PASS |
| 12 | `vehicle_rental_p3_injection` | Domain / Widgets / services | PASS | PASS |
| 13 | `vehicle_rental_p3_admin_commands` | Domain / Widgets / services | PASS | PASS |
| 14 | `rental_studio_p7_actual_app_lab_wide` | Native Quick / integration | PASS | PASS |
| 15 | `rental_studio_p7_actual_app_lab_compact` | Native Quick / integration | PASS | PASS |
| 16 | `rental_studio_pa_fleet_003_wide` | Native Quick / integration | PASS | PASS |
| 17 | `rental_studio_pa_fleet_003_compact` | Native Quick / integration | PASS | PASS |
| 18 | `rental_studio_pa_rentals_004_wide` | Native Quick / integration | PASS | PASS |
| 19 | `rental_studio_pa_rentals_004_compact` | Native Quick / integration | PASS | PASS |
| 20 | `rental_studio_r2_inter_font_wide` | Native Quick / integration | PASS | PASS |
| 21 | `rental_studio_r2_inter_font_compact` | Native Quick / integration | PASS | PASS |
| 22 | `rental_studio_pa_overview_002_wide` | Native Quick / integration | PASS | PASS |
| 23 | `rental_studio_pa_overview_002_compact` | Native Quick / integration | PASS | PASS |
| 24 | `rental_studio_pa_shell_001_wide` | Native Quick / integration | PASS | PASS |
| 25 | `rental_studio_pa_shell_001_compact` | Native Quick / integration | PASS | PASS |
| 26 | `rental_studio_portfolio_catalog_wide` | Native Quick / integration | PASS | PASS |
| 27 | `rental_studio_portfolio_catalog_compact` | Native Quick / integration | PASS | PASS |
| 28 | `rental_studio_p5_session_seed` | Native Quick / integration | PASS | PASS |
| 29 | `rental_studio_p5_session_reopen` | Native Quick / integration | PASS | PASS |
| 30 | `rental_studio_p5_session_tamper` | Native Quick / integration | PASS | PASS |
| 31 | `rental_studio_p5_session_clean` | Native Quick / integration | PASS | PASS |
| 32 | `rental_studio_p5_ui_session_seed` | Native Quick / integration | PASS | PASS |
| 33 | `rental_studio_p5_ui_session_reopen` | Native Quick / integration | PASS | PASS |
| 34 | `rental_studio_p5_ui_session_clean` | Native Quick / integration | PASS | PASS |
| 35 | `rental_studio_p5_ui_write_failure_wide` | Native Quick / integration | PASS | PASS |
| 36 | `rental_studio_p5_ui_write_failure_compact` | Native Quick / integration | PASS | PASS |
| 37 | `rental_studio_p2_model` | Native Quick / integration | PASS | PASS |
| 38 | `rental_studio_p2_qml_wide` | Native Quick / integration | PASS | PASS |
| 39 | `rental_studio_p2_qml_compact` | Native Quick / integration | PASS | PASS |
| 40 | `rental_studio_p2_keyboard_resize` | Native Quick / integration | PASS | PASS |
| 41 | `rental_studio_p2_arrows_focus` | Native Quick / integration | PASS | PASS |
| 42 | `rental_studio_p2_focus_edges` | Native Quick / integration | PASS | PASS |
| 43 | `rental_studio_fleet_photo_wide` | Native Quick / integration | PASS | PASS |
| 44 | `rental_studio_fleet_photo_compact` | Native Quick / integration | PASS | PASS |
| 45 | `rental_studio_p6_fleet_add_wide` | Native Quick / integration | PASS | PASS |
| 46 | `rental_studio_p6_fleet_add_compact` | Native Quick / integration | PASS | PASS |
| 47 | `rental_studio_p6_fleet_remove_wide` | Native Quick / integration | PASS | PASS |
| 48 | `rental_studio_p6_fleet_remove_compact` | Native Quick / integration | PASS | PASS |
| 49 | `rental_studio_p6_archived_delete_wide` | Native Quick / integration | PASS | PASS |
| 50 | `rental_studio_p6_archived_delete_compact` | Native Quick / integration | PASS | PASS |
| 51 | `rental_studio_p6_integrated_wide` | Native Quick / integration | PASS | PASS |
| 52 | `rental_studio_p6_integrated_compact` | Native Quick / integration | PASS | PASS |
| 53 | `rental_studio_p6_cross_process_wide` | Native Quick / integration | PASS | PASS |
| 54 | `rental_studio_p6_cross_process_compact` | Native Quick / integration | PASS | PASS |
| 55 | `rental_studio_ux_s1_scroll_wide` | Native Quick / integration | PASS | PASS |
| 56 | `rental_studio_ux_s1_scroll_compact` | Native Quick / integration | PASS | PASS |
| 57 | `rental_studio_p3_rentals_qml_wide` | Native Quick / integration | PASS | PASS |
| 58 | `rental_studio_p3_rentals_qml_compact` | Native Quick / integration | PASS | PASS |
| 59 | `rental_studio_p3_filter_qml_wide` | Native Quick / integration | PASS | PASS |
| 60 | `rental_studio_p3_filter_qml_compact` | Native Quick / integration | PASS | PASS |
| 61 | `rental_studio_p3_return_qml_wide` | Native Quick / integration | PASS | PASS |
| 62 | `rental_studio_p3_return_qml_compact` | Native Quick / integration | PASS | PASS |
| 63 | `rental_studio_p3_booking_qml_wide` | Native Quick / integration | PASS | PASS |
| 64 | `rental_studio_p3_booking_qml_compact` | Native Quick / integration | PASS | PASS |
| 65 | `rental_studio_p3_archive_qml_wide` | Native Quick / integration | PASS | PASS |
| 66 | `rental_studio_p3_archive_qml_compact` | Native Quick / integration | PASS | PASS |
| 67 | `rental_studio_p5_booking_cancel_wide` | Native Quick / integration | PASS | PASS |
| 68 | `rental_studio_p5_booking_cancel_compact` | Native Quick / integration | PASS | PASS |
| 69 | `rental_studio_p5_stale_quote_wide` | Native Quick / integration | PASS | PASS |
| 70 | `rental_studio_p5_stale_quote_compact` | Native Quick / integration | PASS | PASS |
| 71 | `rental_studio_p5_fleet_booking_wide` | Native Quick / integration | PASS | PASS |
| 72 | `rental_studio_p5_fleet_booking_compact` | Native Quick / integration | PASS | PASS |
| 73 | `rental_studio_ux_ctrl_002_wide` | Native Quick / integration | PASS | PASS |
| 74 | `rental_studio_ux_ctrl_002_compact` | Native Quick / integration | PASS | PASS |
| 75 | `rental_studio_ux_shell_004_wide` | Native Quick / integration | PASS | PASS |
| 76 | `rental_studio_ux_shell_004_compact` | Native Quick / integration | PASS | PASS |
| 77 | `rental_studio_ux_ctrl_003_wide` | Native Quick / integration | PASS | PASS |
| 78 | `rental_studio_ux_ctrl_003_compact` | Native Quick / integration | PASS | PASS |
| 79 | `rental_studio_p6_contract_detail_wide` | Native Quick / integration | PASS | PASS |
| 80 | `rental_studio_p6_contract_detail_compact` | Native Quick / integration | PASS | PASS |
| 81 | `rental_studio_p6_recent_activity_wide` | Native Quick / integration | PASS | PASS |
| 82 | `rental_studio_p6_recent_activity_compact` | Native Quick / integration | PASS | PASS |
| 83 | `rental_studio_p5_overview_wide` | Native Quick / integration | PASS | PASS |
| 84 | `rental_studio_p5_overview_compact` | Native Quick / integration | PASS | PASS |
| 85 | `rental_studio_p4_shared_shell_wide` | Native Quick / integration | PASS | PASS |
| 86 | `rental_studio_p4_shared_shell_compact` | Native Quick / integration | PASS | PASS |
| 87 | `rental_studio_p4_components_wide` | Native Quick / integration | PASS | PASS |
| 88 | `rental_studio_p4_components_compact` | Native Quick / integration | PASS | PASS |
| 89 | `rental_studio_p4_focus_route_wide` | Native Quick / integration | PASS | PASS |
| 90 | `rental_studio_p4_focus_route_compact` | Native Quick / integration | PASS | PASS |
| 91 | `rental_studio_p4_accessibility_wide` | Native Quick / integration | PASS | PASS |
| 92 | `rental_studio_p4_accessibility_compact` | Native Quick / integration | PASS | PASS |
| 93 | `rental_studio_p4_motion_ordinary_wide` | Native Quick / integration | PASS | PASS |
| 94 | `rental_studio_p4_motion_ordinary_compact` | Native Quick / integration | PASS | PASS |
| 95 | `rental_studio_p4_motion_reduced_wide` | Native Quick / integration | PASS | PASS |
| 96 | `rental_studio_p4_motion_reduced_compact` | Native Quick / integration | PASS | PASS |
| 97 | `rental_studio_functional_startup_fit` | Native Quick / integration | PASS | PASS |
| 98 | `rental_studio_p2_synthetic_125` | Native Quick / integration | PASS | PASS |
| 99 | `rental_studio_p2_synthetic_150` | Native Quick / integration | PASS | PASS |
| 100 | `rental_studio_p7_sqlite_money` | Isolated SQL / preflight / recovery | PASS | PASS |
| 101 | `rental_studio_p7_sqlite_constraints` | Isolated SQL / preflight / recovery | PASS | PASS |
| 102 | `rental_studio_p7_sqlite_rollback` | Isolated SQL / preflight / recovery | PASS | PASS |
| 103 | `rental_studio_p7_sqlite_restart` | Isolated SQL / preflight / recovery | PASS | PASS |
| 104 | `rental_studio_p7_sqlite_corrupt` | Isolated SQL / preflight / recovery | PASS | PASS |
| 105 | `rental_studio_p7_preflight_clean` | Isolated SQL / preflight / recovery | PASS | PASS |
| 106 | `rental_studio_p7_preflight_duplicates` | Isolated SQL / preflight / recovery | PASS | PASS |
| 107 | `rental_studio_p7_preflight_legacy` | Isolated SQL / preflight / recovery | PASS | PASS |
| 108 | `rental_studio_p7_preflight_amounts` | Isolated SQL / preflight / recovery | PASS | PASS |
| 109 | `rental_studio_p7_preflight_malformed` | Isolated SQL / preflight / recovery | PASS | PASS |
| 110 | `rental_studio_p7_preflight_encoding` | Isolated SQL / preflight / recovery | PASS | PASS |
| 111 | `rental_studio_p7_report_manifest_clean` | Isolated SQL / preflight / recovery | PASS | PASS |
| 112 | `rental_studio_p7_report_manifest_blocked` | Isolated SQL / preflight / recovery | PASS | PASS |
| 113 | `rental_studio_p7_report_manifest_incomplete` | Isolated SQL / preflight / recovery | PASS | PASS |
| 114 | `rental_studio_p7_report_manifest_overflow` | Isolated SQL / preflight / recovery | PASS | PASS |
| 115 | `rental_studio_p7_backup_snapshot` | Isolated SQL / preflight / recovery | PASS | PASS |
| 116 | `rental_studio_p7_backup_readers` | Isolated SQL / preflight / recovery | PASS | PASS |
| 117 | `rental_studio_p7_backup_uncommitted` | Isolated SQL / preflight / recovery | PASS | PASS |
| 118 | `rental_studio_p7_backup_damaged` | Isolated SQL / preflight / recovery | PASS | PASS |
| 119 | `rental_studio_p7_backup_refuse_overwrite` | Isolated SQL / preflight / recovery | PASS | PASS |
| 120 | `rental_studio_p7_backup_locked` | Isolated SQL / preflight / recovery | PASS | PASS |
| 121 | `rental_studio_p7_backup_restore_roundtrip` | Isolated SQL / preflight / recovery | PASS | PASS |
| 122 | `rental_studio_p7_backup_restore_damaged` | Isolated SQL / preflight / recovery | PASS | PASS |
| 123 | `rental_studio_p7_backup_restore_refuse_overwrite` | Isolated SQL / preflight / recovery | PASS | PASS |
| 124 | `rental_studio_p7_backup_restore_future_schema` | Isolated SQL / preflight / recovery | PASS | PASS |
| 125 | `rental_studio_p7_backup_restore_broken_foreign_key` | Isolated SQL / preflight / recovery | PASS | PASS |
| 126 | `rental_studio_p7_backup_restore_unexpected_sidecar` | Isolated SQL / preflight / recovery | PASS | PASS |
| 127 | `rental_studio_p7_backup_restore_missing_active_index` | Isolated SQL / preflight / recovery | PASS | PASS |
| 128 | `rental_studio_p7_process_recovery` | Isolated SQL / preflight / recovery | PASS | PASS |
| 129 | `rental_studio_p7_process_contention` | Isolated SQL / preflight / recovery | PASS | PASS |
| 130 | `rental_studio_p7_process_restart` | Isolated SQL / preflight / recovery | PASS | PASS |
| 131 | `rental_studio_p7_process_duplicate` | Isolated SQL / preflight / recovery | PASS | PASS |
| 132 | `rental_studio_p7_process_future_schema` | Isolated SQL / preflight / recovery | PASS | PASS |
| 133 | `rental_studio_p7_bridge_booking` | Isolated SQL / preflight / recovery | PASS | PASS |
| 134 | `rental_studio_p7_bridge_lifecycle` | Isolated SQL / preflight / recovery | PASS | PASS |
| 135 | `rental_studio_p7_bridge_failure` | Isolated SQL / preflight / recovery | PASS | PASS |
| 136 | `rental_studio_p7_normalized_lifecycle` | Isolated SQL / preflight / recovery | PASS | PASS |
| 137 | `rental_studio_p7_normalized_rollback` | Isolated SQL / preflight / recovery | PASS | PASS |
| 138 | `rental_studio_p7_normalized_money_ids` | Isolated SQL / preflight / recovery | PASS | PASS |
| 139 | `rental_studio_p7_normalized_money_upper_boundary` | Isolated SQL / preflight / recovery | PASS | PASS |
| 140 | `rental_studio_p7_normalized_future_schema` | Isolated SQL / preflight / recovery | PASS | PASS |
| 141 | `rental_studio_p7_normalized_contention` | Isolated SQL / preflight / recovery | PASS | PASS |
| 142 | `rental_studio_p7_normalized_fleet_snapshot` | Isolated SQL / preflight / recovery | PASS | PASS |
| 143 | `rental_studio_p7_normalized_invalid_return_date` | Isolated SQL / preflight / recovery | PASS | PASS |
| 144 | `rental_studio_p7_normalized_cross_record_integrity` | Isolated SQL / preflight / recovery | PASS | PASS |
| 145 | `rental_studio_p7_normalized_schema_guard` | Isolated SQL / preflight / recovery | PASS | PASS |
| 146 | `rental_studio_p7_normalized_table_contract_guard` | Isolated SQL / preflight / recovery | PASS | PASS |
| 147 | `rental_studio_p7_normalized_issued_id_guard` | Isolated SQL / preflight / recovery | PASS | PASS |
| 148 | `rental_studio_p7_qml_journey` | Isolated SQL / preflight / recovery | PASS | PASS |
| 149 | `rental_studio_p7_qml_rollback` | Isolated SQL / preflight / recovery | PASS | PASS |
| 150 | `rental_studio_p7_qml_read_model` | Isolated SQL / preflight / recovery | PASS | PASS |

Groups: Domain / Widgets / services: 13; Native Quick / integration: 86; Isolated SQL / preflight / recovery: 51. Group classification is based on test names; not measured code coverage. See [architecture and technical debt](../engineering/TECHNICAL_DEBT_REGISTER.md) for mapped rules and untested obligations.
