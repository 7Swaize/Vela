#ifndef VELA_HELPERS_H
#define VELA_HELPERS_H

#include <concepts>
#include <format>
#include <memory>
#include <ranges>

#include "preprocessor.h"

#if defined(_WIN32)
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX
    #endif
    #include <windows.h>
#elif defined(__linux__)
    #ifndef _GNU_SOURCE
        #define _GNU_SOURCE
    #endif
    #include <pthread.h>
#elif defined(__APPLE__)
    #include <pthread.h>
#endif

namespace vela::shared {
    namespace detail {
        template <typename T>
        std::string stringify(T&& t) {
            using std::to_string;
            return to_string(std::forward<T>(t));
        }

#if defined(_WIN32)
        static std::uintptr_t query_stack_low() {
            MEMORY_BASIC_INFORMATION mbi;
            VirtualQuery(&mbi, &mbi, sizeof(mbi));
            return reinterpret_cast<std::uintptr_t>(mbi.AllocationBase);
        }
#elif defined(__linux__)
        // See ref: https://stackoverflow.com/questions/79244268/linux-how-to-get-lowest-possible-stack-address
        //          https://man7.org/linux/man-pages/man3/pthread_getattr_np.3.html
        static std::uintptr_t query_stack_low() {
            pthread_attr_t attr;
            void* stackaddr;
            size_t stacksize;

            // A 'pthread_t' reference exists in the thread control block and necessarily exists for the duration of this call.
            // On x86_64 this exists in the region addressed by the '%fs' segment register.
            if (pthread_getattr_np(pthread_self(), &attr) != 0) return 1;
            if (pthread_attr_getstack(&attr, &stackaddr, &stacksize) != 0) return 1;
            pthread_attr_destroy(&attr);

            return reinterpret_cast<std::uintptr_t>(stackaddr);
        }
#elif defined(__APPLE__)
        // See ref: https://stackoverflow.com/questions/3230815/how-do-i-find-the-base-address-and-size-of-the-stack-on-macos-x
        static std::uintptr_t query_stack_low() {
            pthread_t pt = pthread_self();

            // 'pthread_get_stackaddr_np' returns highest memory address of thread's stack, therefore, we must subtract.
            return reinterpret_cast<std::uintptr_t>(pthread_get_stackaddr_np(pt)) - static_cast<std::uintptr_t>(pthread_get_stacksize_np(pt));
        }
#endif

        // This number is just an educated guess for all normal cases. A more "safe" guess would be like 128-256 KB.
        // But, lets say we are on MacOS and total stack size for worker threads is 512 KB. 64 KB is already 1/8
        // of the total stack space.
        inline constexpr std::size_t max_speculative_stack_frame_size = 64 * 1024;
        static thread_local std::uintptr_t g_stack_limit = query_stack_low();
    } // namespace detail

    // clang-format off
    template <typename T, typename Deleter, typename... Args>
    VELA_FORCE_INLINE std::unique_ptr<T, Deleter> make_unique_with_deleter(Args &&...args) {
        return std::unique_ptr<T, Deleter>(new T(std::forward<Args>(args)...));
    }

    template <typename T, typename Deleter>
    VELA_FORCE_INLINE std::unique_ptr<T, Deleter> adopt_unique_with_deleter(
        typename std::unique_ptr<T, Deleter>::pointer ptr,
        Deleter &&deleter)
    {
        return std::unique_ptr<T, Deleter>(ptr, std::forward<Deleter>(deleter));
    }

    template <std::ranges::input_range T>
    std::string collection_to_string(T&& collection) {
        auto strings = std::forward<T>(collection)
            | std::ranges::views::transform([](const auto& a) {
                return detail::stringify(a);
            })
            | std::ranges::views::join_with(std::string(", "));

        return "[ " + std::ranges::to<std::string>(strings) + " ]";
    }

    template <typename... Args>
    std::string runtime_format(const std::string_view dynamic_fmt, Args &&...args) {
        return std::vformat(dynamic_fmt, std::make_format_args(args...));
    }

    template <typename T>
    std::size_t collection_size_or_zero(const std::optional<T> &value) {
        return value.has_value() ? value->size() : 0;
    }

    template <std::size_t Margin = detail::max_speculative_stack_frame_size>
    VELA_FORCE_INLINE bool sufficient_stack_space_remains() {
        char probe;
        return reinterpret_cast<std::uintptr_t>(&probe) + Margin > detail::g_stack_limit;
    }

    // See ref: https://www.cppstories.com/2019/02/2lines3featuresoverload.html/
    template <typename... Ts>
    struct overload : Ts... { using Ts::operator()...; };

    template <typename T>
    concept RangeValue = std::totally_ordered<T> && requires(T a, T b) {
        { a + b} -> std::convertible_to<T>;
        { a - b} -> std::convertible_to<T>;
    };

    template <RangeValue T>
    struct Range {
        T start; // inclusive
        T end; // exclusive

        constexpr T length() const noexcept {
            return end - start;
        }

        constexpr bool contains(const T& value) const noexcept {
            return start <= value && value < end;
        }

        constexpr bool contains(const Range& other) const noexcept {
            return start <= other.start && other.end <= end;
        }

        constexpr bool intersects(const Range& other) const noexcept {
            return start <= other.end && other.start <= end;
        }

        constexpr bool empty() const noexcept {
            return start == end;
        }

        constexpr Range operator+(const T& offset) const noexcept {
            return { start + offset, end + offset };
        }

        constexpr Range operator-(const T& offset) const noexcept {
            return { start - offset, end - offset };
        }

        constexpr Range& operator+=(const T& offset) noexcept {
            start += offset;
            end += offset;
            return *this;
        }

        constexpr Range& operator-=(const T& offset) noexcept {
            start -= offset;
            end -= offset;
            return *this;
        }
    };
    // clang-format on
} // namespace vela::shared

#endif // VELA_HELPERS_H
