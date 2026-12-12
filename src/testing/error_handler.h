#ifndef ERROR_HANDLER_H
#define ERROR_HANDLER_H

#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/packed_string_array.hpp>

#include <vector>
#include <tuple>
#include <functional>

namespace godot
{
    class ErrorHandler
    {
    public:
        template <class... Args>
        static void printerr(const Variant& p_arg1, const Args&... p_args);

        template <class... Args>
        static void push_error(const Variant& p_arg1, const Args&... p_args);

        template <class... Args>
        static void push_warning(const Variant& p_arg1, const Args&... p_args);

        static std::int64_t get_total_count();
        static std::int64_t get_printerr_count();
        static std::int64_t get_push_error_count();
        static std::int64_t get_push_warning_count();

        static void set_suppress_all(std::tuple<bool, bool, bool> suppress_all);
        static void set_suppress_printerr(bool suppress_printerr);
        static void set_suppress_push_error(bool suppress_push_error);
        static void set_suppress_push_warning(bool suppress_push_warning);

        static std::tuple<bool, bool, bool> get_suppress_all();
        static bool get_suppress_printerr();
        static bool get_suppress_push_error();
        static bool get_suppress_push_warning();

        static PackedStringArray get_last_n_errors(std::int64_t n);
        static PackedStringArray get_last_n_printerrs(std::int64_t n);
        static PackedStringArray get_last_n_push_errors(std::int64_t n);
        static PackedStringArray get_last_n_push_warnings(std::int64_t n);

    private:
        static PackedStringArray get_last_n_messages_helper(
            std::int64_t n, std::int64_t message_count, std::function<String (std::int64_t i)> get_message
        );

        static inline bool s_suppress_printerr = false;
        static inline bool s_suppress_push_error = false;
        static inline bool s_suppress_push_warning = false;

        static inline std::vector<String> s_messages = {};
        static inline std::vector<std::int64_t> s_printerr_message_indexes = {};
        static inline std::vector<std::int64_t> s_push_error_message_indexes = {};
        static inline std::vector<std::int64_t> s_push_warning_message_indexes = {};
    };

    // Implementation

    template <typename... Args>
    void ErrorHandler::printerr(const Variant& p_arg1, const Args&... p_args)
    {
        s_printerr_message_indexes.push_back(s_messages.size());
        s_messages.push_back(UtilityFunctions::str(p_arg1, p_args...));

        if (!s_suppress_printerr)
            UtilityFunctions::printerr(p_arg1, p_args...);
    }

    template <typename... Args>
    void ErrorHandler::push_error(const Variant& p_arg1, const Args&... p_args)
    {
        s_push_error_message_indexes.push_back(s_messages.size());
        s_messages.push_back(UtilityFunctions::str(p_arg1, p_args...));

        if (!s_suppress_push_error)
            UtilityFunctions::push_error(p_arg1, p_args...);
    }

    template <typename... Args>
    void ErrorHandler::push_warning(const Variant& p_arg1, const Args&... p_args)
    {
        s_push_warning_message_indexes.push_back(s_messages.size());
        s_messages.push_back(UtilityFunctions::str(p_arg1, p_args...));

        if (!s_suppress_push_warning)
            UtilityFunctions::push_warning(p_arg1, p_args...);
    }
}

#endif
