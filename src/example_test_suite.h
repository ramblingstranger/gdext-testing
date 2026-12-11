#ifndef EXAMPLE_TEST_SUITE_H
#define EXAMPLE_TEST_SUITE_H

#include "testing/test_suite.h"

namespace godot
{
    class ExampleTestSuite : public Testing::TestSuite
    {
        TEST_SUITE(ExampleTestSuite, Testing::TestSuite)

    protected:
        static void _bind_methods();

    public:
        DECLARE_TEST_CASE(ExampleTestSuite, example_test_case_1)
        DECLARE_TEST_CASE(ExampleTestSuite, example_test_case_2)
    };
}

#endif
