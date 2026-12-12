#include "error_handler.h"

namespace godot
{
    std::int64_t ErrorHandler::get_total_count()
    {
        return s_messages.size();
    }

    std::int64_t ErrorHandler::get_printerr_count()
    {
        return s_printerr_message_indexes.size();
    }

    std::int64_t ErrorHandler::get_push_error_count()
    {
        return s_push_error_message_indexes.size();
    }

    std::int64_t ErrorHandler::get_push_warning_count()
    {
        return s_push_warning_message_indexes.size();
    }

    void ErrorHandler::set_suppress_all(std::tuple<bool, bool, bool> suppress_all)
    {
        s_suppress_printerr = std::get<0>(suppress_all);
        s_suppress_push_error = std::get<1>(suppress_all);
        s_suppress_push_warning = std::get<2>(suppress_all);
    }

    void ErrorHandler::set_suppress_printerr(bool suppress_printerr)
    {
        s_suppress_printerr = suppress_printerr;
    }

    void ErrorHandler::set_suppress_push_error(bool suppress_push_error)
    {
        s_suppress_push_error = suppress_push_error;
    }

    void ErrorHandler::set_suppress_push_warning(bool suppress_push_warning)
    {
        s_suppress_push_warning = suppress_push_warning;
    }

    std::tuple<bool, bool, bool> ErrorHandler::get_suppress_all()
    {
        return {s_suppress_printerr, s_suppress_push_error, s_suppress_push_warning};
    }

    bool ErrorHandler::get_suppress_printerr()
    {
        return s_suppress_printerr;
    }

    bool ErrorHandler::get_suppress_push_error()
    {
        return s_suppress_push_error;
    }

    bool ErrorHandler::get_suppress_push_warning()
    {
        return s_suppress_push_warning;
    }

    PackedStringArray ErrorHandler::get_last_n_errors(std::int64_t n)
    {
        return get_last_n_messages_helper(n, s_messages.size(),
            [&](std::int64_t i) -> String {return s_messages[i];});
    }

    PackedStringArray ErrorHandler::get_last_n_printerrs(std::int64_t n)
    {
        return get_last_n_messages_helper(n, s_printerr_message_indexes.size(),
            [&](std::int64_t i) -> String {return s_messages[s_printerr_message_indexes[i]];});
    }

    PackedStringArray ErrorHandler::get_last_n_push_errors(std::int64_t n)
    {
        return get_last_n_messages_helper(n, s_push_error_message_indexes.size(),
            [&](std::int64_t i) -> String {return s_messages[s_push_error_message_indexes[i]];});
    }

    PackedStringArray ErrorHandler::get_last_n_push_warnings(std::int64_t n)
    {
        return get_last_n_messages_helper(n, s_push_warning_message_indexes.size(),
            [&](std::int64_t i) -> String {return s_messages[s_push_warning_message_indexes[i]];});
    }

    PackedStringArray ErrorHandler::get_last_n_messages_helper(
        std::int64_t n, std::int64_t message_count, std::function<String (std::int64_t i)> get_message
    ) {
        PackedStringArray last_n_messages;
        std::int64_t messages_start_index;
        std::int64_t last_n_messages_size;

        if (message_count < n)
        {
            last_n_messages_size = message_count;
            messages_start_index = 0;
        }
        else
        {
            last_n_messages_size = n;
            messages_start_index = message_count - n;
        }

        last_n_messages.resize(last_n_messages_size);
        for (std::int64_t i = 0; i < last_n_messages_size; ++i)
            last_n_messages[i] = get_message(i + messages_start_index);

        return last_n_messages;
    }
}
