#ifndef RING_BUFFER_H_
#define RING_BUFFER_H_

#include <stdint.h>

#include <algorithm>

template <typename T>
struct Subarray {
  T* start;
  uint32_t len;
};

// RING BUFFER IMPLEMENTATION
// ONLY USE SYNCHRONOUSLY
template <typename T>
class RingBuffer {
 public:
  RingBuffer(uint32_t len) : head_{0}, tail_{0}, len_{len}, count_{0} {
    buf_ = new T[len_];
  };

  RingBuffer(const RingBuffer<T>& other)
      : head_{other.head_}, tail_{other.tail_}, len_{other.len_}, count_{other.count_} {
    buf_ = new T[len_];
    std::copy(other.buf_, other.buf_ + len_, buf_);
  }

  RingBuffer& operator=(const RingBuffer<T>& other) {
    if (this != &other) {
      head_ = other.head_;
      tail_ = other.tail_;
      len_ = other.len_;
      count_ = other.count_;
      delete[] buf_;
      buf_ = new T[len_];
      for (uint32_t i = 0; i < len_; ++i) {
        buf_[i] = other.buf_[i];
      }
    }
    return *this;
  }

  /* Pushes a single element into the ring buffer */
  void push(T in) {
    buf_[tail_] = in;
    tail_ = (tail_ + 1) % len_;
    if (count_ == len_) {
      // Overwriting old data
      head_ = (head_ + 1) % len_;
    } else {
      ++count_;
    }
  }

  /* Pushes an array of elements into the ring buffer */
  void push(T in[], uint32_t len) {
    for (uint32_t i = 0; i < len; ++i) {
      push(in[i]);
    }
  }

  /* Return and remove the largest contiguous subarray from the ring buffer */
  Subarray<T> pop() {
    if (count_ == 0) return {nullptr, 0};
    if (tail_ <= head_) {  // = in case the buffer is full
      Subarray<T> ret_val{buf_ + head_, len_ - head_};
      head_ = 0;
      count_ -= ret_val.len;
      return ret_val;
    }
    Subarray<T> ret_val{buf_ + head_, tail_ - head_};
    head_ = tail_;
    count_ -= ret_val.len;
    return ret_val;
  }

  /* Return the largest contiguous subarray from the ring buffer */
  Subarray<T> get() {
    if (count_ == 0) return {nullptr, 0};
    if (tail_ <= head_) {  // = in case the buffer is full
      Subarray<T> ret_val{buf_ + head_, len_ - head_};
      return ret_val;
    }
    Subarray<T> ret_val{buf_ + head_, tail_ - head_};
    return ret_val;
  }

  /* Returns true if the buffer if emppy, false otherwise */
  bool is_empty() {
    return count_ == 0;
  }

  ~RingBuffer() { delete[] buf_; }

 private:
  uint32_t head_;
  uint32_t tail_;
  uint32_t len_;
  uint32_t count_;

  T* buf_;
};

#endif  // RING_BUFFER_H_
