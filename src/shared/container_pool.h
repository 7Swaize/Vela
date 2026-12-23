#ifndef VELA_CONTAINER_POOL_H
#define VELA_CONTAINER_POOL_H

#include <compare>
#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <vector>

namespace vela::shared {
    namespace detail {
        template <typename T>
        struct reverse_types { };

        template <typename T>
            requires requires {
                typename T::reverse_iterator;
                typename T::const_reverse_iterator;
            }
        struct reverse_types<T> {
        public:
            using reverse_iterator = typename T::reverse_iterator;
            using const_reverse_iterator = typename T::const_reverse_iterator;
        };
    } // namespace detail

    template <typename T>
    concept Poolable =
        std::movable<T> &&
        std::default_initializable<T> &&
        requires(T t, const T ct)
    {
        typename T::value_type;
        typename T::iterator;
        typename T::const_iterator;

        { t.begin() } -> std::convertible_to<typename T::iterator>;
        { t.end() } -> std::convertible_to<typename T::iterator>;
        { ct.begin() } -> std::convertible_to<typename T::const_iterator>;
        { ct.end() } -> std::convertible_to<typename T::const_iterator>;

        t.clear();
    };

    template <typename F, typename T>
    concept PoolableObjectFactory =
        std::invocable<F> &&
        std::same_as<std::invoke_result_t<F>, T> &&
        Poolable<T>;

    template <Poolable T>
    struct DefaultFactory {
        T operator()() const { return T{}; }
    };


    template <Poolable T, PoolableObjectFactory<T> F = DefaultFactory<T>>
    class ContainerPool;

    template <Poolable T>
    class PoolableContainer : detail::reverse_types<T> {
    public:
        using container_type = T;
        using value_type = typename container_type::value_type;
        using difference_type = typename container_type::difference_type;
        using reference = typename container_type::reference;
        using const_reference = typename container_type::const_reference;
        using iterator = typename container_type::iterator;
        using const_iterator = typename container_type::const_iterator;

    public:
        explicit PoolableContainer(T container = T{}) noexcept(std::is_nothrow_constructible_v<T>)
            : m_container(std::move(container)) { }

        PoolableContainer(PoolableContainer &&) = default;
        PoolableContainer& operator=(PoolableContainer &&other) noexcept(std::is_nothrow_move_assignable_v<T>) {
            if (this != &other) {
                release();
                m_container = std::move(other.m_container);
                m_pool = std::move(other.m_pool);
            }
            return *this;
        }

        PoolableContainer(const PoolableContainer&) = delete;
        PoolableContainer& operator=(const PoolableContainer&) = delete;

        ~PoolableContainer() {
            release();
        }

        T &operator*() noexcept { return m_container; }
        const T &operator*() const noexcept { return m_container; }
        T *operator->() noexcept { return std::addressof(m_container); }
        const T *operator->() const noexcept { return std::addressof(m_container); }

        iterator begin() noexcept(noexcept(m_container.begin())) { return m_container.begin(); }
        iterator end() noexcept(noexcept(m_container.end())) { return m_container.end(); }
        const_iterator begin() const noexcept(noexcept(m_container.begin())) { return m_container.begin(); }
        const_iterator end() const noexcept(noexcept(m_container.end())) { return m_container.end(); }
        const_iterator cbegin() const noexcept(noexcept(m_container.cbegin())) { return m_container.cbegin(); }
        const_iterator cend() const noexcept(noexcept(m_container.cend())) { return m_container.cend(); }

        auto rbegin() noexcept(noexcept(typename T::reverse_iterator(end())))
            requires requires { typename T::reverse_iterator; }
        {
            return typename T::reverse_iterator(end());
        }

        auto rend() noexcept(noexcept(typename T::reverse_iterator(begin())))
            requires requires { typename T::reverse_iterator; }
        {
            return typename T::reverse_iterator(begin());
        }

        auto crbegin() const noexcept(noexcept(typename T::const_reverse_iterator(cend())))
            requires requires { typename T::const_reverse_iterator; }
        {
            return typename T::const_reverse_iterator(cend());
        }

        auto crend() const noexcept(noexcept(typename T::const_reverse_iterator(cbegin())))
            requires requires { typename T::const_reverse_iterator; }
        {
            return typename T::const_reverse_iterator(cbegin());
        }

        auto size() const noexcept(noexcept(m_container.size()))
            requires requires(const T &t) { t.size(); }
        {
            return m_container.size();
        }

        bool empty() const noexcept(noexcept(m_container.empty()))
            requires requires(const T &t) { { t.empty() } -> std::same_as<bool>; }
        {
            return m_container.empty();
        }

        void clear() noexcept(noexcept(m_container.clear())) {
            m_container.clear();
        }

        template <typename U>
        decltype(auto) operator[](U &&u) noexcept(noexcept(m_container[std::forward<U>(u)]))
            requires requires(T &t) { t[std::forward<U>(u)]; }
        {
            return m_container[std::forward<U>(u)];
        }

        template <typename U>
        decltype(auto) operator[](U &&u) const noexcept(noexcept(m_container[std::forward<U>(u)]))
            requires requires (const T &t) { t[std::forward<U>(u)]; }
        {
            return m_container[std::forward<U>(u)];
        }

        friend bool operator==(const PoolableContainer &lhs, const PoolableContainer &rhs)
            noexcept(noexcept(lhs.m_container == rhs.m_container))
            requires std::equality_comparable<T>
        {
            return lhs.m_container == rhs.m_container;
        }

        friend auto operator<=>(const PoolableContainer &lhs, const PoolableContainer &rhs)
            noexcept(noexcept(lhs.m_container <=> rhs.m_container))
            requires std::three_way_comparable<T>
        {
            return lhs.m_container <=> rhs.m_container;
        }

    private:
        template <Poolable U, PoolableObjectFactory<U> G>
        friend class ContainerPool;

        PoolableContainer(T container, std::weak_ptr<std::vector<T>> home)
            noexcept(noexcept(std::is_nothrow_move_constructible_v<T>))
                : m_container(std::move(container)), m_pool(std::move(home)) { }

        void release() {
            if (auto lock = m_pool.lock()) {
                try {
                    m_container.clear();
                    lock->push_back(std::move(m_container));
                } catch (...) { }
            }
        }

        T m_container;
        std::weak_ptr<std::vector<T>> m_pool;
    };

    template <Poolable T, PoolableObjectFactory<T> F>
    class ContainerPool {
    public:
        explicit ContainerPool(std::size_t prewarmCount = 0, F factory = F{})
            : m_pool(std::make_shared<std::vector<T>>()), m_factory(std::move(factory))
        {
            m_pool->reserve(prewarmCount);

            for (std::size_t i = 0; i < prewarmCount; ++i) {
                m_pool->push_back(m_factory());
            }
        }

        PoolableContainer<T> acquire() {
            if (m_pool->empty()) {
                return PoolableContainer<T>{m_factory(), m_pool};
            }

            PoolableContainer<T> container{std::move(m_pool->back()), m_pool};
            m_pool->pop_back();
            return container;
        }

    private:
        std::shared_ptr<std::vector<T>> m_pool;
        F m_factory;
    };
} // namespace vela::shared

#endif //VELA_CONTAINER_POOL_H
