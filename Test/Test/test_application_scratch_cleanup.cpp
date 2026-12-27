#include "test_application_service_fixture.hpp"
#include "test_application_scratch.hpp"

// APP-CRED01
FT_TEST(test_application_record_provider_error)
{
    application_auth_service owner;
    ft_string output;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, output.initialize("unchanged"));
    application_scratch scratch;
    application_service_test::fail_entropy = FT_TRUE;
    FT_ASSERT_EQ(FT_ERR_IO, owner.build_credential_record("fixture-password", output));
    FT_ASSERT_EQ(1, application_service_test::entropy_calls);
    FT_ASSERT(output == "unchanged");
    return (1);
}

// APP-CRED04
FT_TEST(test_application_session_token_scratch)
{
    application_auth_service owner;
    ft_string output;
    application_scratch scratch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.generate_login_session_token(output));
    FT_ASSERT_EQ(32U, output.size());
    FT_ASSERT_EQ(1, scratch.small);
    return (1);
}

// APP-CRED06
FT_TEST(test_application_signal_one_time_password_scratch)
{
    application_auth_service owner;
    ft_string output;
    application_scratch scratch;
    FT_ASSERT_EQ(FT_ERR_SUCCESS, owner.generate_login_signal_one_time_password(output));
    FT_ASSERT_EQ(32U, output.size());
    FT_ASSERT_EQ(1, scratch.small);
    return (1);
}
