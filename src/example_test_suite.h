#ifndef EXAMPLE_TEST_SUITE_H
#define EXAMPLE_TEST_SUITE_H

#include "testing/error_handler.h"
#include "testing/test_suite.h"

namespace godot
{
    class ExampleTestSuite : public Testing::TestSuite
    {
        TEST_SUITE(ExampleTestSuite, Testing::TestSuite)

    protected:
        static void _bind_methods()
        {
            BIND_TEST_CASES
        }

    public:
        TEST_CASE(example_test_case_1)
        {
            CHECK_EQUAL(1, 1);
            CHECK_EQUAL(1, 2);

            CHECK_NOT_EQUAL(1, 1);
            CHECK_NOT_EQUAL(1, 2);

            CHECK_EQUAL(0.3, 0.1 + 0.2);
            CHECK_APPROX_EQUAL(0.3, 0.1 + 0.2);
        }

        TEST_CASE(example_test_case_2)
        {
            auto true_with_error = []() -> bool
            {
                ErrorHandler::push_error("test error");
                return true;
            };

            CHECK_TRUE(true_with_error());
            CHECK_FALSE(true_with_error());

            CHECK_NO_ERRORS(true_with_error());
            CHECK_SOME_ERRORS(true_with_error());
        }
    };
}

#endif
