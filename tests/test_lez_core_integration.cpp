// Integration tests for LEZCoreModule — uses the REAL wallet_ffi
// library. No mocking. Limited to network-free, wallet-handle-free pure functions
// so the suite stays deterministic and offline.
//
// Requires the real wallet library (and wallet_ffi.h header) in ../lib at build
// time. Skipped automatically when the library is not found (see CMakeLists.txt).

#include <logos_test.h>
#include "lez_core_module.h"

#include <string>

// account_id_to_base58 and account_id_from_base58 are pure encoding helpers that
// do not require an open wallet, so they can be exercised against the real lib.
LOGOS_TEST(integration_account_id_base58_round_trip) {
    LEZCoreModule module;

    const std::string idHex = std::string(64, 'a');

    const std::string base58 = module.account_id_to_base58(idHex);
    LOGOS_ASSERT_FALSE(base58.empty());

    const std::string decodedHex = module.account_id_from_base58(base58);
    LOGOS_ASSERT_FALSE(decodedHex.empty());
    LOGOS_ASSERT_EQ(decodedHex, idHex);
}

LOGOS_TEST(integration_account_id_from_base58_rejects_garbage) {
    LEZCoreModule module;

    // Clearly invalid base58 input should not decode to a valid id.
    LOGOS_ASSERT_TRUE(module.account_id_from_base58("!!!not-base58!!!").empty());
}

LOGOS_TEST(integration_initial_key_vector_base58) {
    LEZCoreModule module;

    // LEZ AccountId::for_initial_key vector (commitment = 32 bytes of 0x07).
    const std::string idHex =
        "05632aee65b44d0049d2bdef740a5528d4174a379147586752b5a3943a7bf809";
    const std::string expectedBase58 =
        "N2k68narJVM21VGmt8V6nM5o9E38ASXxAwvLZzt7XjE";

    LOGOS_ASSERT_EQ(module.account_id_to_base58(idHex), expectedBase58);
    LOGOS_ASSERT_EQ(module.account_id_from_base58(expectedBase58), idHex);
}
