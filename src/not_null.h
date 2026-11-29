#ifndef INCLUDED_NOT_NULL
#define INCLUDED_NOT_NULL

#include <cstddef>
#include <stdexcept>
#include <type_traits>

template <typename Pointer>
  requires std::is_pointer_v<Pointer>
class not_null {
 public:
  explicit constexpr not_null(Pointer pointer) : _pointer(pointer) {
    if (_pointer == nullptr)
      throw std::invalid_argument{"not_null requires a non-null pointer"};
  }

  not_null(std::nullptr_t) = delete;

  [[nodiscard]] constexpr Pointer get() const noexcept { return _pointer; }
  constexpr Pointer operator->() const noexcept { return get(); }
  constexpr decltype(auto) operator*() const noexcept { return *get(); }

 private:
  Pointer _pointer;
};

#endif
