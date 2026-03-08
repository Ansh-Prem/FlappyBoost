#pragma once
#include <memory>
#include <vector>
#include "core/State.hpp"

class StateStack {
public:
  template <class T, class... Args>
  void push(Args&&... args) {
    m_states.emplace_back(std::make_unique<T>(*this, std::forward<Args>(args)...));
    m_states.back()->onEnter();
  }

  void pop() {
    if (!m_states.empty()) {
      m_states.back()->onExit();
      m_states.pop_back();
    }
  }

  State* top() { return m_states.empty() ? nullptr : m_states.back().get(); }
  bool empty() const { return m_states.empty(); }

private:
  std::vector<std::unique_ptr<State>> m_states;
};