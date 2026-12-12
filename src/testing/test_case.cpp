#include "test_case.h"

#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "testing/test_macros.h"

namespace godot::Testing
{
    TestCase::TestCase(const Callable& body, const String& name)
        : m_body(body), m_name(name)
    {}

    void TestCase::reset()
    {
        m_passed_checks = 0;
        m_failed_checks = 0;
        m_errored_checks = 0;
    }

    Callable TestCase::get_resetter()
    {
        return m_resetter;
    }

    void TestCase::run()
    {
        m_output_lines.clear();

        this->add_output_line(OUTPUT_LEVEL_STANDARD, LINE);
        this->add_output_line(
            OUTPUT_LEVEL_STANDARD,
            vformat("\n%s%s%s running...", TEST_NAME_START, this->get_name(), TEST_NAME_END)
        );
        this->add_output_line(TestCase::OUTPUT_LEVEL_STANDARD, "");

        m_passed_checks = 0;
        m_failed_checks = 0;
        m_errored_checks = 0;

        m_body.call(this);

        this->add_output_line(OUTPUT_LEVEL_STANDARD, "");

        String test_case_results;
        if (m_failed_checks == 0)
            test_case_results = vformat("%s[PASSED]%s", PASSED_START, PASSED_END);
        else if (m_passed_checks == 0)
            test_case_results = vformat("%s[FAILED]%s", FAILED_START, FAILED_END);
        else
            test_case_results = vformat("%s[MIXED]%s", MIXED_START, MIXED_END);
        if (m_errored_checks > 0)
            test_case_results += vformat(" %swith errors%s", ERRORED_START, ERRORED_END);

        this->add_output_line(
            OUTPUT_LEVEL_STANDARD,
            vformat("%s%s%s results: %s", TEST_NAME_START, this->get_name(), TEST_NAME_END, test_case_results)
        );
        this->add_output_line(
            OUTPUT_LEVEL_STANDARD,
            vformat("    checks passed: %s%s%s", PASSED_START, m_passed_checks, PASSED_END)
        );
        this->add_output_line(
            OUTPUT_LEVEL_STANDARD,
            vformat("    checks failed: %s%s%s", FAILED_START, m_failed_checks, FAILED_END)
        );
        this->add_output_line(
            OUTPUT_LEVEL_STANDARD,
            vformat("    checks with unexpected errors: %s%s%s", ERRORED_START, m_errored_checks, ERRORED_END)
        );
        this->add_output_line(TestCase::OUTPUT_LEVEL_STANDARD, "");
        this->add_output_line(OUTPUT_LEVEL_STANDARD, LINE);

        if (m_run_output_level != TestCase::OUTPUT_LEVEL_NONE)
            UtilityFunctions::print_rich(String("\n").join(this->get_output_lines(m_run_output_level)));
    }

    Callable TestCase::get_runner()
    {
        return m_runner;
    }

    void TestCase::set_run_output_level(OutputLevel run_output_level)
    {
        m_run_output_level = run_output_level;
    }

    TestCase::OutputLevel TestCase::get_run_output_level() const
    {
        return m_run_output_level;
    }

    PackedStringArray TestCase::get_output_lines(OutputLevel output_level) const
    {
        if (output_level == OUTPUT_LEVEL_NONE)
            return {};

        PackedStringArray output_lines;
        for (const auto& [line_output_level, line_output] : m_output_lines)
        {
            if (line_output_level <= output_level)
                output_lines.push_back(line_output);
        }
        return output_lines;
    }

    String TestCase::get_name()
    {
        return m_name;
    }

    std::int64_t TestCase::get_passed_checks() const
    {
        return m_passed_checks;
    }

    std::int64_t TestCase::get_failed_checks() const
    {
        return m_failed_checks;
    }

    std::int64_t TestCase::get_errored_checks() const
    {
        return m_errored_checks;
    }

    void TestCase::_validate_property(PropertyInfo& property) const
    {
        if (VISIBLE_PROPERTIES.count(property.name) == 0)
            property.usage &= ~PROPERTY_USAGE_EDITOR;
    }

    void TestCase::_bind_methods()
    {
        ClassDB::bind_method(D_METHOD("reset"), &TestCase::reset);
        ClassDB::bind_method(D_METHOD("get_resetter"), &TestCase::get_resetter);
        ADD_PROPERTY(PropertyInfo(Variant::CALLABLE, "resetter", PROPERTY_HINT_TOOL_BUTTON, "Reset test case,Reload", PROPERTY_USAGE_EDITOR), "", "get_resetter");

        ClassDB::bind_method(D_METHOD("run"), &TestCase::run);
        ClassDB::bind_method(D_METHOD("get_runner"), &TestCase::get_runner);
        ADD_PROPERTY(PropertyInfo(Variant::CALLABLE, "runner", PROPERTY_HINT_TOOL_BUTTON, "Run test case,Play", PROPERTY_USAGE_EDITOR), "", "get_runner");

        BIND_ENUM_CONSTANT(OUTPUT_LEVEL_NONE);
        BIND_ENUM_CONSTANT(OUTPUT_LEVEL_STANDARD);
        BIND_ENUM_CONSTANT(OUTPUT_LEVEL_VERBOSE);

        ClassDB::bind_method(D_METHOD("set_run_output_level", "run_output_level"), &TestCase::set_run_output_level);
        ClassDB::bind_method(D_METHOD("get_run_output_level"), &TestCase::get_run_output_level);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "run_output_level", PROPERTY_HINT_ENUM, "None,Standard,Verbose"), "set_run_output_level", "get_run_output_level");

        ClassDB::bind_method(D_METHOD("get_output_lines", "output_level"), &TestCase::get_output_lines);

        ClassDB::bind_method(D_METHOD("get_name"), &TestCase::get_name);
        ADD_PROPERTY(PropertyInfo(Variant::STRING, "name", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_name");

        ClassDB::bind_method(D_METHOD("get_passed_checks"), &TestCase::get_passed_checks);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "passed_checks", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_passed_checks");

        ClassDB::bind_method(D_METHOD("get_failed_checks"), &TestCase::get_failed_checks);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "failed_checks", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_failed_checks");

        ClassDB::bind_method(D_METHOD("get_errored_checks"), &TestCase::get_errored_checks);
        ADD_PROPERTY(PropertyInfo(Variant::INT, "errored_checks", PROPERTY_HINT_NONE, "", PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR), "", "get_errored_checks");
    }

    void TestCase::add_output_line(OutputLevel output_level, const String& output_line)
    {
        if (output_level != OUTPUT_LEVEL_NONE)
            m_output_lines.push_back({output_level, output_line});
    }

    void TestCase::set_passed_checks(std::int64_t passed_checks)
    {
        if (m_passed_checks != passed_checks)
        {
            m_passed_checks = passed_checks;
            this->emit_changed();
        }
    }

    void TestCase::set_failed_checks(std::int64_t failed_checks)
    {
        if (m_failed_checks != failed_checks)
        {
            m_failed_checks = failed_checks;
            this->emit_changed();
        }
    }

    void TestCase::set_errored_checks(std::int64_t errored_checks)
    {
        if (m_errored_checks != errored_checks)
        {
            m_errored_checks = errored_checks;
            this->emit_changed();
        }
    }

    void TestCase::change_passed_checks(std::int64_t delta_passed_checks)
    {
        this->set_passed_checks(m_passed_checks + delta_passed_checks);
    }

    void TestCase::change_failed_checks(std::int64_t delta_failed_checks)
    {
        this->set_failed_checks(m_failed_checks + delta_failed_checks);
    }

    void TestCase::change_errored_checks(std::int64_t delta_errored_checks)
    {
        this->set_errored_checks(m_errored_checks + delta_errored_checks);
    }
}
