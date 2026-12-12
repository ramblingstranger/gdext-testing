#ifndef TEST_CASE_H
#define TEST_CASE_H

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>

#include <set>
#include <vector>

namespace godot::Testing
{
    class TestCase : public Resource
    {
        GDCLASS(TestCase, Resource)

    public:
        explicit TestCase(const Callable& body = {}, const String& name = "");

        void reset();
        Callable get_resetter();

        void run();
        Callable get_runner();

        enum OutputLevel
        {
            OUTPUT_LEVEL_NONE,
            OUTPUT_LEVEL_STANDARD,
            OUTPUT_LEVEL_VERBOSE,
        };

        void set_run_output_level(OutputLevel run_output_level);
        OutputLevel get_run_output_level() const;

        PackedStringArray get_output_lines(OutputLevel output_level) const;

        String get_name();

        std::int64_t get_passed_checks() const;
        std::int64_t get_failed_checks() const;
        std::int64_t get_errored_checks() const;

    protected:
        void _validate_property(PropertyInfo& property) const;

        static void _bind_methods();

    private:
        friend class TestSuite;

        void add_output_line(OutputLevel output_level, const String& output_line);

        void set_passed_checks(std::int64_t passed_checks);
        void set_failed_checks(std::int64_t failed_checks);
        void set_errored_checks(std::int64_t errored_checks);

        void change_passed_checks(std::int64_t delta_passed_checks);
        void change_failed_checks(std::int64_t delta_failed_checks);
        void change_errored_checks(std::int64_t delta_errored_checks);

        Callable m_body;
        String m_name;

        Callable m_resetter = Callable(this, "reset");
        Callable m_runner = Callable(this, "run");

        OutputLevel m_run_output_level = OUTPUT_LEVEL_VERBOSE;
        std::vector<std::pair<OutputLevel, String>> m_output_lines;

        std::int64_t m_passed_checks = 0;
        std::int64_t m_failed_checks = 0;
        std::int64_t m_errored_checks = 0;

        const String LINE = String("-").repeat(80);

        const std::set<StringName> VISIBLE_PROPERTIES =
        {
            "resetter",
            "runner",
            "run_output_level",
            "name",
            "passed_checks",
            "failed_checks",
            "errored_checks",
        };
    };
}

VARIANT_ENUM_CAST(godot::Testing::TestCase::OutputLevel);

#endif
