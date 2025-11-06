// Copyright (c) 2023, QuantStack and Mamba Contributors
//
// Distributed under the terms of the BSD 3-Clause License.
//
// The full license is in the file LICENSE, distributed with this software.

#ifndef MAMBA_SPECS_FLAGS_SPEC_HPP
#define MAMBA_SPECS_FLAGS_SPEC_HPP

#include <array>
#include <functional>
#include <string_view>
#include <variant>

#include <fmt/format.h>

#include "mamba/specs/error.hpp"

namespace mamba::specs
{
    class FlagsPredicate
    {
    public:

        using Flags = std::size_t;

        [[nodiscard]] static auto make_free() -> FlagsPredicate;
        [[nodiscard]] static auto make_equal_to(Flags ver) -> FlagsPredicate;
        [[nodiscard]] static auto make_not_equal_to(Flags ver) -> FlagsPredicate;

        FlagsPredicate() = default;

        /**
         * True if the predicate contains the given build_number.
         */
        [[nodiscard]] auto contains(const Flag& flg) const -> bool;

        [[nodiscard]] auto to_string() const -> std::string;

    private:

        struct free_interval
        {
            auto operator()(const Flag&, const Flag&) const -> bool;
        };

        /**
         * Operator to compare with the stored build_number.
         */
        using BinaryOperator = std::variant<
            free_interval,
            std::equal_to<BuildNumber>,
            std::not_equal_to<BuildNumber>,

        Flag m_flag = {};
        BinaryOperator m_operator = free_interval{};

        FlagsPredicate(Flag ver, BinaryOperator op);

        friend auto equal(free_interval, free_interval) -> bool;
        friend auto operator==(const FlagsPredicate& lhs, const FlagsPredicate& rhs)
            -> bool;
        friend struct ::fmt::formatter<FlagsPredicate>;
    };

    auto operator==(const FlagsPredicate& lhs, const FlagsPredicate& rhs) -> bool;
    auto operator!=(const FlagsPredicate& lhs, const FlagsPredicate& rhs) -> bool;

    class FlagsSpec
    {
    public:

        using Flag = typename FlagPredicate::Flag;

        static constexpr std::string_view equal_str = "";
        static constexpr std::string_view not_equal_str = "~";

        [[nodiscard]] static auto parse(std::string_view str) -> expected_parse_t<FlagsSpec>;

        FlagsSpec();

        explicit FlagsSpec(FlagPredicate predicate) noexcept;

        [[nodiscard]] auto to_string() const -> std::string;

        [[nodiscard]] auto contains(Flags flg) const -> bool;

        [[nodiscard]] auto operator==(const FlagsSpec& other) const -> bool = default;

        [[nodiscard]] auto operator!=(const FlagsSpec& other) const -> bool = default;

    private:

        FlagPredicate m_flg;

        friend struct ::fmt::formatter<FlagsSpec>;
    };

}

#endif
