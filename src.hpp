#pragma once
#include <new>
#include <utility>

namespace sjtu {

template <typename _Tp>
class unique_ptr {
 private:
  _Tp *ptr_;

 public:
  // default construct nullptr
  unique_ptr() : ptr_(nullptr) {}

  unique_ptr(const unique_ptr &) = delete;

  // move construct: take ownership, null other
  unique_ptr(unique_ptr &&other) : ptr_(other.ptr_) { other.ptr_ = nullptr; }

  // construct from raw pointer (explicit)
  explicit unique_ptr(_Tp *p) : ptr_(p) {}

  // destructor: delete held pointer
  ~unique_ptr() { delete ptr_; }

  unique_ptr &operator=(const unique_ptr &) = delete;

  // move assign: release current then take other's and null it
  unique_ptr &operator=(unique_ptr &&other) {
    if (this != &other) {
      delete ptr_;
      ptr_ = other.ptr_;
      other.ptr_ = nullptr;
    }
    return *this;
  }

  // reset to null, deleting managed object
  void reset() {
    delete ptr_;
    ptr_ = nullptr;
  }

  // release ownership and return raw pointer
  _Tp *release() {
    _Tp *tmp = ptr_;
    ptr_ = nullptr;
    return tmp;
  }

  // get raw pointer without transferring ownership
  _Tp *get() const { return ptr_; }

  // dereference operators
  _Tp &operator*() { return *ptr_; }
  _Tp *operator->() { return ptr_; }
};

static_assert(sizeof(unique_ptr<int>) <= sizeof(void *));

template <typename _Tp>
unique_ptr<_Tp> make_unique(const _Tp &val) {
  return unique_ptr<_Tp>(new _Tp(val));
}

}  // namespace sjtu

