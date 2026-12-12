#ifndef TEST_SUITE_H
#define TEST_SUITE_H

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/math.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>
#include <godot_cpp/variant/typed_array.hpp>

#include <vector>

#include "testing/test_case.h"
#include "testing/test_macros.h"

namespace godot::Testing
{
    class TestSuite : public Node
    {
        GDCLASS(TestSuite, Node)

    public:
        void reset_all_test_cases();
        void run_all_test_cases();

        Callable get_all_test_cases_resetter();
        Callable get_all_test_cases_runner();

        void set_run_output_level(TestCase::OutputLevel run_output_level);
        TestCase::OutputLevel get_run_output_level() const;

        PackedStringArray get_output_lines(TestCase::OutputLevel output_level) const;

        std::int64_t get_passed_test_cases() const;
        std::int64_t get_mixed_test_cases() const;
        std::int64_t get_failed_test_cases() const;
        std::int64_t get_errored_test_cases() const;

        TypedArray<Ref<TestCase>> get_all_test_cases();

        void _notification(int what);

    protected:
        void add_beginning_output_line(TestCase::OutputLevel output_level, const String& output_line);
        void add_ending_output_line(TestCase::OutputLevel output_level, const String& output_line);

        static void add_output_line(const Ref<TestCase>& test_case, TestCase::OutputLevel output_level, const String& output_line);

        static void set_passed_checks(const Ref<TestCase>& test_case, std::int64_t passed_checks);
        static void set_failed_checks(const Ref<TestCase>& test_case, std::int64_t failed_checks);
        static void set_errored_checks(const Ref<TestCase>& test_case, std::int64_t errored_checks);

        static void change_passed_checks(const Ref<TestCase>& test_case, std::int64_t delta_passed_checks);
        static void change_failed_checks(const Ref<TestCase>& test_case, std::int64_t delta_failed_checks);
        static void change_errored_checks(const Ref<TestCase>& test_case, std::int64_t delta_errored_checks);

        static void _bind_methods();

        template <class T>
        static void bind_test_case(
            const char* test_case_name,
            void (T::*set_test_case)(const Ref<TestCase>&),
            Ref<TestCase> (T::*get_test_case)() const,
            void (T::*test_case_body)(const Ref<TestCase>&)
        );

        std::vector<Ref<TestCase>> m_all_test_cases;

    private:
        Callable m_all_test_cases_resetter = Callable(this, "reset_all_test_cases");
        Callable m_all_test_cases_runner = Callable(this, "run_all_test_cases");

        TestCase::OutputLevel m_run_output_level = TestCase::OUTPUT_LEVEL_STANDARD;
        std::vector<std::pair<TestCase::OutputLevel, String>> m_beginning_output_lines;
        std::vector<std::pair<TestCase::OutputLevel, String>> m_ending_output_lines;

        std::int64_t m_passed_test_cases = 0;
        std::int64_t m_mixed_test_cases = 0;
        std::int64_t m_failed_test_cases = 0;
        std::int64_t m_errored_test_cases = 0;

        const String LINE = String("=").repeat(80);
    };

    template <class T>
    void TestSuite::bind_test_case(
        const char* test_case_name,
        void (T::*set_test_case)(const Ref<TestCase>&),
        Ref<TestCase> (T::*get_test_case)() const,
        void (T::*test_case_body)(const Ref<TestCase>&)
    ) {
        auto get_class_static = T::get_class_static;
        ClassDB::bind_method(D_METHOD(vformat("set_%s", test_case_name), test_case_name), set_test_case);
        ClassDB::bind_method(D_METHOD(vformat("get_%s", test_case_name)), get_test_case);
        ADD_PROPERTY(
            PropertyInfo(
                Variant::OBJECT,
                test_case_name,
                PROPERTY_HINT_RESOURCE_TYPE,
                "TestCase",
                PROPERTY_USAGE_READ_ONLY | PROPERTY_USAGE_EDITOR
            ),
            vformat("set_%s", test_case_name),
            vformat("get_%s", test_case_name)
        );
        ClassDB::bind_method(D_METHOD(vformat("%s_test_case_body", test_case_name)), test_case_body);
    }

    template <class T>
    String to_string(const T& t)
    {
        return UtilityFunctions::str(t);
    }

    template <class T>
    bool approx_equal(T a, T b)
    {
        return a.is_equal_approx(b);
    }
    template <>
    inline bool approx_equal(double a, double b)
    {
        return Math::is_equal_approx(a, b);
    }
    template <>
    inline bool approx_equal(float a, float b)
    {
        return Math::is_equal_approx(a, b);
    }
}

#endif
