add_executable(drogular_tests
    core/core_app_tests.cpp
    core/core_demo_startup_tests.cpp
    core/core_expected_tests.cpp
    core/core_principal_tests.cpp
    core/core_principal_claims_tests.cpp
    core/core_security_context_tests.cpp
    core/core_authorization_tests.cpp
    core/core_authentication_adapter_tests.cpp
    core/core_http_security_policy_tests.cpp
    core/core_http_authentication_integration_tests.cpp
    core/core_session_authentication_adapter_tests.cpp
    core/core_health_tests.cpp
    job_runtime/job_sse_drogon_tests.cpp
    job_runtime/job_registry_tests.cpp
    core/core_interactions_resources_tests.cpp
    core/core_job_client_resources_tests.cpp
    core/core_offline_tests.cpp
    core/core_ui_resources_tests.cpp
    core/core_application_inspection_tests.cpp
    core/core_infrastructure_diagnostics_tests.cpp
    core/core_diagnostics_page_tests.cpp
    core/core_application_options_tests.cpp
    core/core_application_profile_tests.cpp
    core/core_action_result_tests.cpp
    core/core_action_context_tests.cpp
    core/core_action_renderer_tests.cpp
    core/core_action_handler_tests.cpp
    core/core_action_response_tests.cpp
    core/core_action_integration_tests.cpp
    core/core_action_validation_error_tests.cpp
    core/core_component_registry_tests.cpp
    core/core_component_renderer_tests.cpp
    core/core_component_tests.cpp
    core/core_component_lifecycle_tests.cpp
    core/core_component_state_tests.cpp
    core/core_component_state_subscription_tests.cpp
    core/core_compiled_template_tests.cpp
    core/core_dependency_graph_tests.cpp
    core/core_http_graphql_client_tests.cpp
    core/core_in_process_graphql_client_tests.cpp
    core/core_graphql_client_tests.cpp
    core/core_graphql_result_tests.cpp
    core/core_graphql_tests.cpp
    core/core_graphql_mutation_tests.cpp
    core/core_graphql_request_tests.cpp
    core/core_graphql_response_tests.cpp
    core/core_graphql_server_tests.cpp
    core/core_graphql_variables_tests.cpp
    core/core_form_validator_tests.cpp
    core/core_inject_tests.cpp
    core/core_locale_support_tests.cpp
    core/core_localization_resources_tests.cpp
    core/core_pwa_scripts_tests.cpp
    core/core_pwa_html_tests.cpp
    core/core_pwa_page_support_tests.cpp
    core/core_render_context_tests.cpp
    core/core_services_tests.cpp
    core/core_session_tests.cpp
    core/core_session_store_tests.cpp
    core/core_state_tests.cpp
    core/core_shared_state_tests.cpp
    core/core_store_pattern_tests.cpp
    core/core_static_file_resolver_tests.cpp
    core/core_static_file_content_type_tests.cpp
    core/core_static_file_response_tests.cpp
    core/core_static_file_etag_tests.cpp
    core/core_static_file_last_modified_tests.cpp
    core/core_template_component_tests.cpp
    core/core_template_engine_tests.cpp
    core/core_template_expression_tests.cpp
    core/core_template_page_tests.cpp
    core/core_template_tokenizer_tests.cpp
    core/core_template_ast_tests.cpp
    core/core_template_parser_tests.cpp
    core/core_template_runtime_tests.cpp
    core/core_template_renderable_tests.cpp
    core/core_template_cache_tests.cpp
    core/core_template_source_cache_tests.cpp
    core/core_template_diagnostics_tests.cpp
    core/core_template_loader_tests.cpp
    core/core_template_preprocessor_tests.cpp
    core/core_validation_result_tests.cpp
    core/core_pagination_tests.cpp
    core/core_pagination_model_tests.cpp
    core/core_page_support_tests.cpp
    core/core_page_auth_support_tests.cpp
    core/core_auth_support_tests.cpp
    core/core_testing_tests.cpp
    core/core_translation_support_tests.cpp
    core/core_file_translation_provider_tests.cpp
    core/core_client_localization_catalog_tests.cpp
    core/core_translation_catalog_validator_tests.cpp
    core/core_query_string_builder_tests.cpp
    core/core_request_parameters_tests.cpp
    core/core_url_tests.cpp
    core/core_navigation_context_tests.cpp
    core/core_action_auth_support_tests.cpp
    core/core_route_pattern_tests.cpp
    core/core_json_conversion_tests.cpp
    core/core_request_context_state_tests.cpp
    core/core_request_context_bridge_tests.cpp
    core/core_process_metrics_tests.cpp
    core/core_runtime_diagnostics_tests.cpp
    support/html_test_support_tests.cpp
    # todo_pwa
    ../examples/todo_pwa/todo_page.cpp
    todo_pwa/todo_pwa_todo_page_tests.cpp
    todo_pwa/todo_pwa_todo_store_tests.cpp
    # auth_sample
    ../examples/auth_sample/auth_service.cpp
    auth_sample/auth_sample_auth_service_tests.cpp
    auth_sample/auth_sample_login_action_tests.cpp
    auth_sample/auth_sample_logout_action_tests.cpp
    auth_sample/auth_sample_home_page_tests.hpp
    auth_sample/auth_sample_dashboard_page_tests.cpp
    auth_sample/auth_sample_admin_page_tests.cpp
    auth_sample/auth_sample_demo_authentication_adapter_tests.cpp
    auth_sample/auth_sample_multi_method_tests.cpp
    auth_sample/auth_sample_authorization_playground_tests.cpp
    # repository_sample
    repository_sample/repository_sample_user_repository_tests.cpp
    repository_sample/repository_sample_users_page_tests.cpp
    repository_sample/repository_sample_create_user_action_tests.cpp
)

target_compile_definitions(drogular_tests
    PRIVATE
    DROGULAR_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)

# AuthSample multi-method tests compile API Key/JWT demo adapters directly.
# They use SHA256, HMAC and CRYPTO_memcmp from OpenSSL Crypto.
find_package(OpenSSL
    REQUIRED
        COMPONENTS Crypto
)

target_link_libraries(drogular_tests
    PRIVATE
    Drogular::drogular
    GTest::gtest_main
    OpenSSL::Crypto
)

target_include_directories(drogular_tests
    PRIVATE
    ${CMAKE_SOURCE_DIR}/tests
    ${CMAKE_SOURCE_DIR}/examples/todo_pwa
    ${CMAKE_SOURCE_DIR}/examples/auth_sample
    ${CMAKE_SOURCE_DIR}/examples/repository_sample
    ${CMAKE_SOURCE_DIR}/examples/mini_store
    ${CMAKE_SOURCE_DIR}/examples/portal_demo
    ${CMAKE_SOURCE_DIR}/examples/system_monitor_pwa
)

add_executable(drogular_mini_store_tests
    mini_store/mini_store_store_tests.cpp
    mini_store/mini_store_application_tests.cpp
)

target_compile_definitions(drogular_mini_store_tests
    PRIVATE
    DROGULAR_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)

target_include_directories(drogular_mini_store_tests
    PRIVATE
    ${CMAKE_SOURCE_DIR}/tests
    ${CMAKE_SOURCE_DIR}/examples/mini_store
)

target_link_libraries(drogular_mini_store_tests
    PRIVATE
    Drogular::drogular
    GTest::gtest_main
)

add_executable(drogular_portal_demo_tests
    ../examples/portal_demo/features/projects/graphql/documents/project_queries.cpp
    ../examples/portal_demo/features/projects/graphql/documents/project_mutations.cpp
    ../examples/portal_demo/features/users/graphql/documents/user_queries.cpp
    ../examples/portal_demo/features/users/graphql/documents/user_mutations.cpp
    ../examples/portal_demo/features/departments/graphql/documents/department_queries.cpp
    ../examples/portal_demo/features/departments/graphql/documents/department_mutations.cpp
    ../examples/portal_demo/features/department_members/graphql/documents/department_member_queries.cpp
    ../examples/portal_demo/features/department_members/graphql/documents/department_member_mutations.cpp
    ../examples/portal_demo/features/project_types/graphql/documents/project_type_queries.cpp
    ../examples/portal_demo/features/project_types/graphql/documents/project_type_mutations.cpp
    ../examples/portal_demo/features/roles/graphql/documents/role_queries.cpp
    ../examples/portal_demo/features/roles/graphql/documents/role_mutations.cpp
    ../examples/portal_demo/data/portal_dataset.cpp
    portal_demo/portal_graphql_project_provider_tests.cpp
    portal_demo/portal_dataset_graphql_client_tests.cpp
    portal_demo/portal_graphql_user_provider_tests.cpp
    portal_demo/portal_application_tests.cpp
    portal_demo/portal_task_provider_tests.cpp
    portal_demo/portal_auth_tests.cpp
    portal_demo/portal_localization_tests.cpp
    portal_demo/portal_project_query_tests.cpp
    portal_demo/portal_user_query_tests.cpp
    portal_demo/portal_department_query_tests.cpp
    portal_demo/portal_department_member_provider_tests.cpp
    portal_demo/portal_graphql_department_provider_tests.cpp
    portal_demo/portal_graphql_department_member_provider_tests.cpp
    portal_demo/portal_core_tests.cpp
    portal_demo/portal_dataset_tests.cpp
    portal_demo/portal_schema_tests.cpp
    portal_demo/portal_dataset_schema_validator_tests.cpp
    portal_demo/portal_schema_mapper_tests.cpp
    portal_demo/portal_graphql_selection_builder_tests.cpp
    portal_demo/portal_graphql_document_builder_tests.cpp
    portal_demo/portal_startup_tests.cpp
    portal_demo/portal_inspection_contributor_tests.cpp
    portal_demo/portal_graphql_role_provider_tests.cpp
    portal_demo/portal_reference_provider_contract_tests.cpp
    portal_demo/portal_ui_component_tests.cpp
)

target_compile_definitions(drogular_portal_demo_tests
    PRIVATE
    DROGULAR_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)

target_include_directories(drogular_portal_demo_tests
    PRIVATE
    ${CMAKE_SOURCE_DIR}/tests
    ${CMAKE_SOURCE_DIR}/examples/portal_demo
)

target_link_libraries(drogular_portal_demo_tests
    PRIVATE
    Drogular::drogular
    GTest::gtest_main
)

add_executable(drogular_system_monitor_pwa_tests
    ../examples/system_monitor_pwa/pages/dashboard_page.cpp
    ../examples/system_monitor_pwa/pages/board_page.cpp
    ../examples/system_monitor_pwa/pages/offline_page.cpp
    ../examples/system_monitor_pwa/actions/gpio_status_action.cpp
    ../examples/system_monitor_pwa/actions/hardware_fragment_action.cpp
    ../examples/system_monitor_pwa/ui/hardware_fragment_component.cpp
    ../examples/system_monitor_pwa/actions/gpio_fragment_action.cpp
    ../examples/system_monitor_pwa/ui/gpio_fragment_component.cpp
    ../examples/system_monitor_pwa/actions/i2c_status_action.cpp
    ../examples/system_monitor_pwa/actions/i2c_fragment_action.cpp
    ../examples/system_monitor_pwa/ui/i2c_fragment_component.cpp
    ../examples/system_monitor_pwa/actions/process_status_action.cpp
    ../examples/system_monitor_pwa/actions/process_fragment_action.cpp
    ../examples/system_monitor_pwa/ui/processes_fragment_component.cpp
    ../examples/system_monitor_pwa/actions/spi_status_action.cpp
    ../examples/system_monitor_pwa/actions/spi_fragment_action.cpp
    ../examples/system_monitor_pwa/ui/spi_fragment_component.cpp
    ../examples/system_monitor_pwa/actions/uart_status_action.cpp
    ../examples/system_monitor_pwa/actions/uart_fragment_action.cpp
    ../examples/system_monitor_pwa/ui/uart_fragment_component.cpp
    ../examples/system_monitor_pwa/actions/system_status_action.cpp
    ../examples/system_monitor_pwa/actions/system_fragment_action.cpp
    ../examples/system_monitor_pwa/ui/system_fragment_component.cpp
    system_monitor_pwa/system_monitor_model_tests.cpp
    system_monitor_pwa/runtime_options_tests.cpp
    system_monitor_pwa/macos_system_metrics_provider_tests.cpp
    system_monitor_pwa/linux_system_metrics_provider_tests.cpp
    system_monitor_pwa/raspberry_pi_probe_tests.cpp
    system_monitor_pwa/gpiod_gpio_provider_tests.cpp
    system_monitor_pwa/linux_hardware_capability_probe_tests.cpp
    system_monitor_pwa/gpio_service_tests.cpp
    system_monitor_pwa/gpio_status_action_tests.cpp
    system_monitor_pwa/gpio_fragment_action_tests.cpp
    system_monitor_pwa/i2c_tools_provider_tests.cpp
    system_monitor_pwa/i2c_gpio_correlator_tests.cpp
    system_monitor_pwa/i2c_service_tests.cpp
    system_monitor_pwa/i2c_status_action_tests.cpp
    system_monitor_pwa/process_list_parser_tests.cpp
    system_monitor_pwa/process_service_tests.cpp
    system_monitor_pwa/process_status_action_tests.cpp
    system_monitor_pwa/process_fragment_action_tests.cpp
    system_monitor_pwa/process_dashboard_assets_tests.cpp
    system_monitor_pwa/i2c_dashboard_assets_tests.cpp
    system_monitor_pwa/spidev_spi_provider_tests.cpp
    system_monitor_pwa/spi_gpio_correlator_tests.cpp
    system_monitor_pwa/spi_service_tests.cpp
    system_monitor_pwa/spi_status_action_tests.cpp
    system_monitor_pwa/spi_dashboard_assets_tests.cpp
    system_monitor_pwa/linux_uart_provider_tests.cpp
    system_monitor_pwa/board_gpio_metadata_tests.cpp
    system_monitor_pwa/uart_gpio_correlator_tests.cpp
    system_monitor_pwa/uart_service_tests.cpp
    system_monitor_pwa/uart_status_action_tests.cpp
    system_monitor_pwa/uart_dashboard_assets_tests.cpp
    system_monitor_pwa/gpio_dashboard_assets_tests.cpp
    system_monitor_pwa/ssh_client_tests.cpp
    system_monitor_pwa/libssh_client_tests.cpp
    system_monitor_pwa/ssh_system_reader_tests.cpp
    system_monitor_pwa/system_monitor_service_tests.cpp
    system_monitor_pwa/system_monitor_formatters_tests.cpp
    system_monitor_pwa/system_monitor_dashboard_page_tests.cpp
    system_monitor_pwa/hardware_board_page_tests.cpp
    system_monitor_pwa/hardware_fragment_action_tests.cpp
    system_monitor_pwa/system_monitor_pwa_identity_tests.cpp
    system_monitor_pwa/system_monitor_pwa_identity_routes_tests.cpp
    system_monitor_pwa/system_monitor_localization_tests.cpp
    system_monitor_pwa/hardware_board_assets_tests.cpp
    system_monitor_pwa/system_monitor_pwa_tests.cpp
    system_monitor_pwa/system_monitor_status_action_tests.cpp
    system_monitor_pwa/system_fragment_action_tests.cpp
)

target_compile_definitions(drogular_system_monitor_pwa_tests
    PRIVATE
    DROGULAR_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)

target_include_directories(drogular_system_monitor_pwa_tests
    PRIVATE
    ${CMAKE_SOURCE_DIR}/tests
    ${CMAKE_SOURCE_DIR}/examples/system_monitor_pwa
)

target_link_libraries(drogular_system_monitor_pwa_tests
    PRIVATE
    Drogular::drogular
    GTest::gtest_main
    system_monitor_core
)

add_executable(drogular_localization_check_tests
    localization_check/localization_check_tests.cpp
)

target_link_libraries(drogular_localization_check_tests
    PRIVATE
    drogular_localization_check_support
    GTest::gtest_main
)

add_executable(drogular_project_generator_tests
    project_generator/project_generator_generation_tests.cpp
    project_generator/project_generator_file_renderer_tests.cpp
    project_generator/project_generator_embedded_template_tests.cpp
    project_generator/project_generator_template_registry_tests.cpp
    project_generator/drogular_cli_options_tests.cpp
)

target_link_libraries(drogular_project_generator_tests
    PRIVATE
    Drogular::project_generator
    drogular_cli_support
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(drogular_tests)
gtest_discover_tests(drogular_mini_store_tests)
gtest_discover_tests(drogular_portal_demo_tests)
gtest_discover_tests(drogular_project_generator_tests)
gtest_discover_tests(drogular_localization_check_tests)
gtest_discover_tests(drogular_system_monitor_pwa_tests)

# Exercise the actual PortalDemo service worker lifecycle when Node.js is available.
find_program(DROGULAR_NODE_EXECUTABLE NAMES node)
if(DROGULAR_NODE_EXECUTABLE)
    add_test(
        NAME drogular_portal_demo_service_worker_cache_isolation
        COMMAND "${DROGULAR_NODE_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/portal_demo/portal_service_worker_tests.js"
    )
endif()

# Keep example localization catalogs complete in every CTest/CI run.
add_test(
    NAME drogular_portal_demo_localization_catalog
    COMMAND
        $<TARGET_FILE:drogular_localization_check>
        "${CMAKE_SOURCE_DIR}/examples/portal_demo/resources/localization"
        --reference en
)

add_test(
    NAME drogular_mini_store_localization_catalog
    COMMAND
        $<TARGET_FILE:drogular_localization_check>
        "${CMAKE_SOURCE_DIR}/examples/mini_store/resources/localization"
        --reference en
)

# Generated-project smoke tests verify that official starters remain buildable
# against the current Drogular source tree, without following a released Git tag.
# They require the CLI executable, so library-only test configurations skip them.
if(TARGET drogular_cli)
    set(DROGULAR_GENERATED_PROJECT_SMOKE_ROOT
        "${CMAKE_CURRENT_BINARY_DIR}/generated_project_smoke"
    )

    foreach(template_id IN ITEMS minimal pwa)
        add_test(
            NAME "drogular_generated_${template_id}_smoke"
            COMMAND
                ${CMAKE_COMMAND}
                "-DDROGULAR_CLI=$<TARGET_FILE:drogular_cli>"
                "-DDROGULAR_SOURCE_DIR=${CMAKE_SOURCE_DIR}"
                "-DSMOKE_ROOT=${DROGULAR_GENERATED_PROJECT_SMOKE_ROOT}"
                "-DTEMPLATE_ID=${template_id}"
                "-DPARENT_DROGON_DIR=${Drogon_DIR}"
                -P "${CMAKE_CURRENT_SOURCE_DIR}/project_generator/generated_project_smoke.cmake"
        )
    endforeach()
endif()

# Independent Job Core smoke test: does not require a running HTTP server.
add_executable(drogular_job_runtime_smoke
    job_runtime/job_runtime_smoke.cpp
)
target_link_libraries(drogular_job_runtime_smoke
    PRIVATE Drogular::drogular
)
add_test(
    NAME drogular_job_runtime_smoke
    COMMAND drogular_job_runtime_smoke
)

# Explicit, transport-independent job initiator propagation.
add_executable(drogular_job_identity_smoke
    job_runtime/job_identity_smoke.cpp
)
target_link_libraries(drogular_job_identity_smoke
    PRIVATE Drogular::drogular
)
add_test(
    NAME drogular_job_identity_smoke
    COMMAND drogular_job_identity_smoke
)

# Bounded retention of terminal jobs, without eviction of active work.
add_executable(drogular_job_retention_smoke
    job_runtime/job_retention_smoke.cpp
)
target_link_libraries(drogular_job_retention_smoke
    PRIVATE Drogular::drogular
)
add_test(
    NAME drogular_job_retention_smoke
    COMMAND drogular_job_retention_smoke
)

# Job event replay, overflow and runtime lifecycle integration.
add_executable(drogular_job_events_smoke
    job_runtime/job_events_smoke.cpp
)
target_link_libraries(drogular_job_events_smoke
    PRIVATE Drogular::drogular
)
add_test(
    NAME drogular_job_events_smoke
    COMMAND drogular_job_events_smoke
)

# Process-local Job diagnostics and event observer accounting.
add_executable(drogular_job_diagnostics_smoke
    job_runtime/job_diagnostics_smoke.cpp
)
target_link_libraries(drogular_job_diagnostics_smoke
    PRIVATE Drogular::drogular
)
add_test(
    NAME drogular_job_diagnostics_smoke
    COMMAND drogular_job_diagnostics_smoke
)

# Cooperative pause/resume and cancel/shutdown wakeups.
add_executable(drogular_job_pause_smoke
    job_runtime/job_pause_smoke.cpp
)
target_link_libraries(drogular_job_pause_smoke
    PRIVATE Drogular::drogular
)
add_test(
    NAME drogular_job_pause_smoke
    COMMAND drogular_job_pause_smoke
)

# Real HTTP routing regression: resolver-only tests cannot detect 404s caused
# by Drogon route matching. Uses a separate process to avoid global app state.
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_executable(drogular_static_files_http_server
        http_static_files_server.cpp
    )
    target_link_libraries(drogular_static_files_http_server
        PRIVATE Drogular::drogular
    )
    add_test(
        NAME drogular_static_files_http_smoke
        COMMAND "${Python3_EXECUTABLE}"
            "${CMAKE_CURRENT_SOURCE_DIR}/http_static_files_smoke.py"
            "$<TARGET_FILE:drogular_static_files_http_server>"
    )
    set_tests_properties(drogular_static_files_http_smoke
        PROPERTIES TIMEOUT 25
    )
endif()