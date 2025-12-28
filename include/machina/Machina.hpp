#ifndef BEBOP_MACHINA_MACHINA_HPP
#define BEBOP_MACHINA_MACHINA_HPP

#include <stdexcept>
#include <type_traits>
#include <utility>

namespace bebop::machina
{

/**
 * @brief Transition struct to define a transition at compile time
 */
template <auto FromState, typename PayloadT, auto ToState>
struct Transition
{
  static_assert(!std::is_same_v<PayloadT, void>,
                "Do not use void type as a payload type, void is reserved by machina when no transition is found");

  static constexpr auto From = FromState;
  static constexpr auto To = ToState;
  using Payload = PayloadT;
};

/**
 * @brief General type list
 */
template <typename... Ts>
struct TypeList
{
};

/*
 * @brief Helper struct to find a transition by state and Input type
 */
template <typename Input, typename List>
struct FindTransition;

template <typename Input, typename T, typename... Rest>
struct FindTransition<Input, TypeList<T, Rest...>>
{
  static constexpr bool Match = std::is_same_v<T::Payload, std::decay_t<Input>>;

  using Type = std::conditional_t<Match, T, typename FindTransition<Input, TypeList<Rest...>>::Type>;
};

/*
 * @brief Base case, transition not found
 */
template <typename Input>
struct FindTransition<Input, TypeList<>>
{
  using Type = void;
};

/*
 * @brief The machina struct, each user of the api must inherit it and use CRTP
 *
 */
template <typename Child, typename State>
struct Machina
{
  constexpr explicit Machina(State initial) noexcept : m_state(initial) {}

  template <typename Input>
  void next(Input&& input)
  {
    using Transitions = typename Child::Transitions;

    using T = typename FindTransition<Input, Transitions>::Type;

    static_assert(!std::is_same_v<T, void>, "No transitions found");

    if (m_state != T::From)
      throw std::runtime_error("Invalid transition");

    auto* child = static_cast<Child*>(this);

    child->onPayload(std::move(input));
    m_state = T::To;
  }

  State state() const noexcept { return m_state; }

 protected:
  State m_state;
};

}  // namespace bebop::machina

#endif  // BEBOP_MACHINA_MACHINA_HPP
