#include <gtest/gtest.h>

#include <machina/Machina.hpp>

using namespace bebop::machina;

enum class State
{
  Idle,
  Working,
  Finished
};

struct IdleToWorkingPayload
{
};

struct WorkingToFinishedPayload
{
};

using Transitions = TypeList<Transition<State::Idle, IdleToWorkingPayload, State::Working>,
                             Transition<State::Working, WorkingToFinishedPayload, State::Finished> >;

struct TestFSM : Machina<TestFSM, State>
{
  using Base = Machina<TestFSM, State>;
  using Transitions = ::Transitions;

  constexpr TestFSM() noexcept : Base(State::Idle) {}

  void onPayload(IdleToWorkingPayload payload) {}

  void onPayload(WorkingToFinishedPayload payload) {}
};

TEST(Machina, SimpleTransition)
{
  TestFSM fsm;

  EXPECT_EQ(fsm.state(), State::Idle);

  fsm.next(IdleToWorkingPayload{});
  EXPECT_EQ(fsm.state(), State::Working);

  fsm.next(WorkingToFinishedPayload{});
  EXPECT_EQ(fsm.state(), State::Finished);
}

TEST(Machina, InvalidTransition)
{
  TestFSM fsm;
  EXPECT_THROW(fsm.next(WorkingToFinishedPayload{}), std::runtime_error);
}
