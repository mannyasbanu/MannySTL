template <typename T>
class MannyVector{
  private:
    T* data;
    size_t size_;
    size_t capacity_;
    void resize(int newCapacity);
  public:
    MannyVector();
    ~MannyVector();
    MannyVector(const MannyVector& other);
    MannyVector& operator=(const MannyVector& other);
    void push_back(const T& value);
    void pop_back();
    T& operator[](size_t index);
    size_t size() const;
    size_t capacity() const;
};

template <typename T>
MannyVector<T>::MannyVector():data(nullptr),size_(0),capacity_(0){}

template <typename T>
MannyVector<T>::~MannyVector(){
  delete[] data; // deallocates a block of memory on the heap
}

// Copy constructor - deep copy: allocates new memory and copies every element
// e.g. MannyVector b = a; MannyVector b(a);
// without this default shallow copy shares pointer causing double-free crash
template <typename T>
MannyVector<T>::MannyVector(const MannyVector& other):size_(other.size_), capacity_(other.capacity_), data_(new T[other.capacity_]){ // initialiser list
  // use memcpy for trivial types (int, double) and loop for non-trivial (string)
  if constexpr(std::is_trivially_copyable_v<T>){ // constexpr checks at compile time, no runtime overhead
    std::memcpy(data_, other.data_, size_ * sizeof(T));
  } else {
    for(size_t i = 0; i < size_; ++i) // size_t avoids signed/unsigned comparison
      data_[i] = other.data_[i];
  }
}

// Copy assignment
template <typname T>
MannyVector& MannyVector<T>::operator=(const MannyVector<T>& other){
  // guard against self-assignment
  if(this == &other) return *this;
  // free old resources
  delete[] data_;
  // allocate new resources
  data_ = new T[other.capacity_];
  capacity_ = other.capacity_;
  size_ = other.size_;
  // use memcpy for trivial types and loop for non-trivial
  if constexpr(std::is_trivally_copyable_v<T>){
    std::memcpy(data_, other.data_, size_ * sizeof(T));
  } else {
    for(size_t i = 0; i < size_; ++i)
      data_[i] = other.data_[i];
  }
  return *this;
}

template <typename T>
MannyVector<T>::push_back(const T& value){
  if(size_ == capacity_){
    resize(capacity_ == 0 ? 1 : capacity_ * 1.6);
  }
  data[size_++] = value;
}

<template <typename T>
MannyVector<T>::resize(int newCapacity){
  // allocate new memory
  T* newData = new T[newCapacity];
  // copy over old
  int copySize = size_ < newCapacity ? size_ : newCapacity;
  for(int i = 0; i < copySize; ++i){
    newData[i] = this->data[i];
  }
  // destruct old
  delete[] this->data;
  // update state
  this->data = newData;
  this->capacity_ = newCapacity;
  this->size_ = copySize;
}