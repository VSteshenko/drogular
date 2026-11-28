add_executable(auth_sample
    main.cpp
    auth_service.cpp
)

target_link_libraries(auth_sample
    PRIVATE
        drogular
)

# Demonstration adapters use OpenSSL for constant-time digest comparison and
# HS256 verification. Drogular Core does not gain a crypto dependency.
find_package(OpenSSL
    REQUIRED
        COMPONENTS
            Crypto
)

target_link_libraries(auth_sample
    PRIVATE
        OpenSSL::Crypto
)