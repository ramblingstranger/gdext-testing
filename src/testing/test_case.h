#ifndef TEST_CASE_H
#define TEST_CASE_H

#include <godot_cpp/classes/resource.hpp>

#include <set>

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

        String get_name();

        void set_suppress_details(bool suppress_details);
        bool get_suppress_details() const;

        void set_passed_checks(std::int64_t passed_checks);
        std::int64_t get_passed_checks() const;
        void change_passed_checks(std::int64_t delta_passed_checks);

        void set_failed_checks(std::int64_t failed_checks);
        std::int64_t get_failed_checks() const;
        void change_failed_checks(std::int64_t delta_failed_checks);

        void set_errored_checks(std::int64_t errored_checks);
        std::int64_t get_errored_checks() const;
        void change_errored_checks(std::int64_t delta_errored_checks);

    protected:
        void _validate_property(PropertyInfo& property) const;

        static void _bind_methods();

    private:
        Callable m_body;
        String m_name;

        Callable m_resetter = Callable(this, "reset");
        Callable m_runner = Callable(this, "run");

        bool m_suppress_details = false;

        std::int64_t m_passed_checks = 0;
        std::int64_t m_failed_checks = 0;
        std::int64_t m_errored_checks = 0;

        const String LINE = String("-").repeat(80);

        const std::set<StringName> VISIBLE_PROPERTIES =
        {
            "resetter",
            "runner",
            "name",
            "suppress_details",
            "passed_checks",
            "failed_checks",
            "errored_checks",
        };
    };
}

#endif
