#include "testing/test_suite.h"

#include <godot_cpp/variant/utility_functions.hpp>

namespace godot::Testing
{
    void TestSuite::reset_all_test_cases()
    {
        m_all_test_cases.clear();
        for (const Dictionary& property_dict : this->get_property_list())
        {
            if (property_dict["class_name"] == StringName("TestCase"))
            {
                const String& test_case_name = property_dict["name"];
                Ref<TestCase> test_case = memnew(TestCase(
                    Callable(this, vformat("%s_test_case_body", test_case_name)),
                    test_case_name.capitalize()
                ));
                m_all_test_cases.push_back(test_case);
                this->set(test_case_name, m_all_test_cases.back());
            }
        }

        m_passed_test_cases = 0;
        m_mixed_test_cases = 0;
        m_failed_test_cases = 0;
        m_errored_test_cases = 0;
    }

    void TestSuite::run_all_test_cases()
    {
        m_beginning_output_lines.clear();
        m_ending_output_lines.clear();

        this->add_beginning_output_line(TestCase::OUTPUT_LEVEL_STANDARD, LINE);
        this->add_beginning_output_line(
            TestCase::OUTPUT_LEVEL_STANDARD,
            vformat("\n%s%s%s running...", TEST_NAME_START, this->get_class().capitalize(), TEST_NAME_END)
        );
        this->add_beginning_output_line(TestCase::OUTPUT_LEVEL_STANDARD, "");
        this->add_beginning_output_line(TestCase::OUTPUT_LEVEL_STANDARD, LINE);

        this->reset_all_test_cases();

        for (const Ref<TestCase>& test_case : m_all_test_cases)
        {
            if (!test_case.is_valid())
                continue;

            TestCase::OutputLevel previous_run_output_level = test_case->get_run_output_level();
            test_case->set_run_output_level(TestCase::OUTPUT_LEVEL_NONE);
            test_case->run();
            test_case->set_run_output_level(previous_run_output_level);

            if (test_case->get_failed_checks() == 0)
                m_passed_test_cases++;
            else if (test_case->get_passed_checks() == 0)
                m_failed_test_cases++;
            else
                m_mixed_test_cases++;

            if (test_case->get_errored_checks() > 0)
                m_errored_test_cases++;
        }

        String test_suite_results;

        if (m_failed_test_cases == 0 && m_mixed_test_cases == 0)
            test_suite_results = vformat("%s[PASSED]%s", PASSED_START, PASSED_END);
        else if (m_passed_test_cases == 0 && m_mixed_test_cases == 0)
            test_suite_results = vformat("%s[FAILED]%s", FAILED_START, FAILED_END);
        else
            test_suite_results = vformat("%s[MIXED]%s", MIXED_START, MIXED_END);

        if (m_errored_test_cases > 0)
            test_suite_results += vformat(" %swith errors%s", ERRORED_START, ERRORED_END);

        this->add_ending_output_line(TestCase::OUTPUT_LEVEL_STANDARD, LINE);
        this->add_ending_output_line(
            TestCase::OUTPUT_LEVEL_STANDARD,
            vformat("\n%s%s%s results: %s", TEST_NAME_START, this->get_class().capitalize(), TEST_NAME_END, test_suite_results)
        );
        this->add_ending_output_line(
            TestCase::OUTPUT_LEVEL_STANDARD,
            vformat("    test cases passed: %s%s%s", PASSED_START, m_passed_test_cases, PASSED_END)
        );
        this->add_ending_output_line(
            TestCase::OUTPUT_LEVEL_STANDARD,
            vformat("    test cases mixed: %s%s%s", MIXED_START, m_mixed_test_cases, MIXED_END)
        );
        this->add_ending_output_line(
            TestCase::OUTPUT_LEVEL_STANDARD,
            vformat("    test cases failed: %s%s%s", FAILED_START, m_failed_test_cases, FAILED_END)
        );
        this->add_ending_output_line(
            TestCase::OUTPUT_LEVEL_STANDARD,
            vformat("    test cases with unexpected errors: %s%s%s", ERRORED_START, m_errored_test_cases, ERRORED_END)
        );
        this->add_ending_output_line(TestCase::OUTPUT_LEVEL_STANDARD, "");
        this->add_ending_output_line(TestCase::OUTPUT_LEVEL_STANDARD, LINE);

        if (m_run_output_level != TestCase::OUTPUT_LEVEL_NONE)
            UtilityFunctions::print_rich(String("\n").join(this->get_output_lines(m_run_output_level)));
    }

    Callable TestSuite::get_all_test_cases_resetter()
    {
        return m_all_test_cases_resetter;
    }

    Callable TestSuite::get_all_test_cases_runner()
    {
        return m_all_test_cases_runner;
    }

    void TestSuite::set_run_output_level(TestCase::OutputLevel run_output_level)
    {
        m_run_output_level = run_output_level;
    }

    TestCase::OutputLevel TestSuite::get_run_output_level() const
    {
        return m_run_output_level;
    }

    PackedStringArray TestSuite::get_output_lines(TestCase::OutputLevel output_level) const
    {
        if (output_level == TestCase::OUTPUT_LEVEL_NONE)
            return {};

        PackedStringArray output_lines;

        for (const auto& [line_output_level, line_output] : m_beginning_output_lines)
        {
            if (line_output_level <= output_level)
                output_lines.push_back(line_output);
        }

        for (const Ref<TestCase>& test_case : m_all_test_cases)
        {
            if (test_case != nullptr)
                output_lines.append_array(test_case->get_output_lines(output_level));
        }

        for (const auto& [line_output_level, line_output] : m_ending_output_lines)
        {
            if (line_output_level <= output_level)
                output_lines.push_back(line_output);
        }

        return output_lines;
    }

    std::int64_t TestSuite::get_passed_test_cases() const
    {
        return m_passed_test_cases;
    }

    std::int64_t TestSuite::get_mixed_test_cases() const
    {
        return m_mixed_test_cases;
    }

    std::int64_t TestSuite::get_failed_test_cases() const
    {
        return m_failed_test_cases;
    }

    std::int64_t TestSuite::get_errored_test_cases() const
    {
        return m_errored_test_cases;
    }

    TypedArray<Ref<TestCase>> TestSuite::get_all_test_cases()
    {
        TypedArray<Ref<TestCase>> test_cases;
        for (const Ref<TestCase>& test_case : m_all_test_cases)
            test_cases.push_back(test_case);
        return test_cases;
    }

    void TestSuite::_notification(int what)
    {
        if (what == NOTIFICATION_READY)
            this->reset_all_test_cases();
    }

    void TestSuite::add_beginning_output_line(TestCase::OutputLevel output_level, const String& output_line)
    {
        if (output_level != TestCase::OUTPUT_LEVEL_NONE)
            m_beginning_output_lines.push_back({output_level, output_line});
    }

    void TestSuite::add_ending_output_line(TestCase::OutputLevel output_level, const String& output_line)
    {
        if (output_level != TestCase::OUTPUT_LEVEL_NONE)
            m_ending_output_lines.push_back({output_level, output_line});
    }

    void TestSuite::add_output_line(const Ref<TestCase>& test_case, TestCase::OutputLevel output_level, const String& output_line)
    {
        test_case->add_output_line(output_level, output_line);
    }

    void TestSuite::set_passed_checks(const Ref<TestCase>& test_case, std::int64_t passed_checks)
    {
        test_case->set_passed_checks(passed_checks);
    }

    void TestSuite::set_failed_checks(const Ref<TestCase>& test_case, std::int64_t failed_checks)
    {
        test_case->set_failed_checks(failed_checks);
    }

    void TestSuite::set_errored_checks(const Ref<TestCase>& test_case, std::int64_t errored_checks)
    {
        test_case->set_errored_checks(errored_checks);
    }

    void TestSuite::change_passed_checks(const Ref<TestCase>& test_case, std::int64_t delta_passed_checks)
    {
        test_case->change_passed_checks(delta_passed_checks);
    }

    void TestSuite::change_failed_checks(const Ref<TestCase>& test_case, std::int64_t delta_failed_checks)
    {
        test_case->change_failed_checks(delta_failed_checks);
    }

    void TestSuite::change_errored_checks(const Ref<TestCase>& test_case, std::int64_t delta_errored_checks)
    {
        test_case->change_errored_checks(delta_errored_checks);
    }

    void TestSuite::_bind_methods()
    {
        ClassDB::bind_method(D_METHOD("reset_all_test_cases"), &TestSuite::reset_all_test_cases);
        ClassDB::bind_method(D_METHOD("get_all_test_cases_resetter"), &TestSuite::get_all_test_cases_resetter);
        ADD_PROPERTY(PropertyInfo(Variant::CALLABLE, "all_test_cases_resetter", PROPERTY_HINT_TOOL_BUTTON, "Reset all test cases,Reload", PROPERTY_USAGE_EDITOR), "", "get_all_test_cases_resetter");

        ClassDB::bind_method(D_METHOD("run_all_test_cases"), &TestSuite::run_all_test_cases);
        ClassDB::bind_method(D_METHOD("get_all_test_cases_runner"), &TestSuite::get_all_test_cases_runner);
        ADD_PROPERTY(PropertyInfo(Variant::CALLABLE, "all_test_cases_runner", PROPERTY_HINT_TOOL_BUTTON, "Run all test cases,Play", PROPERTY_USAGE_EDITOR), "", "get_all_test_cases_runner");

        ClassDB::bind_method(D_METHOD("get_run_output_level"), &TestSuite::get_run_output_level);
        ClassDB::bind_method(D_METHOD("set_run_output_level", "run_output_level"), &TestSuite::set_run_output_level);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "run_output_level", PROPERTY_HINT_ENUM, "None,Standard,Verbose"), "set_run_output_level", "get_run_output_level");

        ClassDB::bind_method(D_METHOD("get_output_lines", "output_level"), &TestSuite::get_output_lines);

        ClassDB::bind_method(D_METHOD("get_passed_test_cases"), &TestSuite::get_passed_test_cases);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "passed_test_cases", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_passed_test_cases");

        ClassDB::bind_method(D_METHOD("get_mixed_test_cases"), &TestSuite::get_mixed_test_cases);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "mixed_test_cases", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_mixed_test_cases");

        ClassDB::bind_method(D_METHOD("get_failed_test_cases"), &TestSuite::get_failed_test_cases);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "failed_test_cases", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_failed_test_cases");

        ClassDB::bind_method(D_METHOD("get_errored_test_cases"), &TestSuite::get_errored_test_cases);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "errored_test_cases", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_errored_test_cases");

        ClassDB::bind_method(D_METHOD("get_all_test_cases"), &TestSuite::get_all_test_cases);
    }
}
