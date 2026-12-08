#pragma once
#include <algorithm>
#include <stdexcept>
#include <utility>

template <typename K, typename V, typename Compare>
AdaptableHeapPriorityQueue<K,V,Compare>::AdaptableHeapPriorityQueue() : heap_{}, comp_{}, nextId_{1} {}

template <typename K, typename V, typename Compare>
AdaptableHeapPriorityQueue<K,V,Compare>::AdaptableHeapPriorityQueue(Compare comp) : heap_{}, comp_{std::move(comp)}, nextId_{1} {}

template <typename K, typename V, typename Compare>
AdaptableHeapPriorityQueue<K,V,Compare>::~AdaptableHeapPriorityQueue(){ for(auto e:heap_) delete e; }

template <typename K, typename V, typename Compare>
AdaptableHeapPriorityQueue<K,V,Compare>::AdaptableHeapPriorityQueue(AdaptableHeapPriorityQueue&& other) 
noexcept : heap_(std::move(other.heap_)), comp_(std::move(other.comp_)), nextId_(other.nextId_) { 
    for(std::size_t i=0;i<heap_.size();++i) heap_[i]->index=i; other.heap_.clear(); other.nextId_=1; }


template <typename K, typename V, typename Compare>
AdaptableHeapPriorityQueue<K,V,Compare>& AdaptableHeapPriorityQueue<K,V,Compare>::operator=(AdaptableHeapPriorityQueue&& other) noexcept { 
    if(this==&other)return *this; 
    for(auto e:heap_)delete e; heap_=std::move(other.heap_); comp_=std::move(other.comp_); nextId_=other.nextId_; 
    for(std::size_t i=0;i<heap_.size();++i)heap_[i]->index=i; other.heap_.clear(); other.nextId_=1; 
    return *this; }


template <typename K, typename V, typename Compare>
std::size_t AdaptableHeapPriorityQueue<K,V,Compare>::size() const noexcept{return heap_.size();}


template <typename K, typename V, typename Compare>
bool AdaptableHeapPriorityQueue<K,V,Compare>::empty() const noexcept{
    return heap_.empty();}

template <typename K, typename V, typename Compare>
bool AdaptableHeapPriorityQueue<K,V,Compare>::less(EntryPtr a,EntryPtr b) const{
    return comp_(a->key,b->key);}

template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::swapEntries(std::size_t i,std::size_t j) noexcept{
    std::swap(heap_[i],heap_[j]);heap_[i]->index=i;heap_[j]->index=j;}

template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::upHeap(std::size_t i){
    while(i>0){std::size_t p=(i-1)/2;
        if(!less(heap_[i],heap_[p]))break;
        swapEntries(i,p);i=p;}}

template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::downHeap(std::size_t i){
    while(true){std::size_t l=2*i+1;
        if(l>=heap_.size())break;
        std::size_t r=l+1,c=l;
        if(r<heap_.size()&&less(heap_[r],heap_[l]))c=r;
        if(!less(heap_[c],heap_[i]))break;
        swapEntries(i,c);i=c;}}

template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::bubble(std::size_t i){
    if(i>0&&less(heap_[i],heap_[(i-1)/2]))upHeap(i);
    else downHeap(i);
}

template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::validateHandle(EntryPtr e) const{
  if (e == nullptr) {
        throw std::invalid_argument(
            "Invalid or stale priority-queue entry handle");
    }

    if (e->index >= heap_.size()) {
        throw std::invalid_argument(
            "Invalid or stale priority-queue entry handle");
    }

    if (heap_[e->index] != e) {
        throw std::invalid_argument(
            "Invalid or stale priority-queue entry handle");
    }
}


template <typename K, typename V, typename Compare>
typename AdaptableHeapPriorityQueue<K,V,Compare>::EntryPtr AdaptableHeapPriorityQueue<K,V,Compare>::insert(const K& key,const V& value){
    // TODO: allocate, append, assign index/id, then up-heap.
       EntryPtr e = new Entry{key, value, heap_.size(), nextId_++};

    heap_.push_back(e);

    upHeap(e->index);

    return e;
}

template <typename K, typename V, typename Compare>
const typename AdaptableHeapPriorityQueue<K,V,Compare>::Entry& AdaptableHeapPriorityQueue<K,V,Compare>::min() const{if(empty())
 if (empty()) {
        throw std::out_of_range("min() on empty priority queue");
    }

    return *heap_.front();
}

template <typename K, typename V, typename Compare>
typename AdaptableHeapPriorityQueue<K,V,Compare>::Entry AdaptableHeapPriorityQueue<K,V,Compare>::removeMin(){
    if (empty()) {
        throw std::logic_error("removeMin() on empty priority queue");
    }

    Entry result = *heap_.front();

    EntryPtr removed = heap_.front();

    if (heap_.size() == 1) {
        heap_.pop_back();
        delete removed;
        return result;
    }

    heap_.front() = heap_.back();
    heap_.pop_back();

    heap_.front()->index = 0;

    downHeap(0);

    delete removed;

    return result;
}

template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::remove(EntryPtr e){
    validateHandle(e);

    std::size_t i = e->index;

    if (i == heap_.size() - 1) {
        heap_.pop_back();
        delete e;
        return;
    }

    heap_[i] = heap_.back();
    heap_.pop_back();

    heap_[i]->index = i;

    delete e;

    bubble(i);
}


template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::replaceKey( EntryPtr e, const K& k) {

 validateHandle(e);

    e->key = k;

    bubble(e->index);
}


template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::replaceValue(EntryPtr e,const V& v){
    validateHandle(e);

    e->value = v;
}

template <typename K, typename V, typename Compare>
void AdaptableHeapPriorityQueue<K,V,Compare>::buildHeap(std::vector<std::pair<K,V>> entries) {
    /* TODO: bottom-up construction, not repeated insert */
    for (auto e : heap_) {
        delete e;
    }

    heap_.clear();

   
    for (const auto& item : entries) {
        EntryPtr e = new Entry{
            item.first,
            item.second,
            heap_.size(),
            nextId_++
        };

        heap_.push_back(e);
    }

    if (!heap_.empty()) {
        for (int i = static_cast<int>(heap_.size() / 2) - 1;
             i >= 0; --i) {

            downHeap(static_cast<std::size_t>(i));
        }
    }
}


template <typename K, typename V, typename Compare>
bool AdaptableHeapPriorityQueue<K,V,Compare>::validHeap() const noexcept{
    for(std::size_t i=1;i<heap_.size();++i)
    {std::size_t p=(i-1)/2;
        if(less(heap_[i],heap_[p])||heap_[i]->index!=i)
        return false;
    }   return true;
}


template <typename T, typename Compare>
void heapSort(std::vector<T>& values,Compare comp){
    // TODO: implement in-place heap sort. Default comparator must produce ascending order.
     std::size_t n = values.size();


    auto downHeap = [&](std::size_t i, std::size_t heapSize) {

        while (true) {
            std::size_t left = 2 * i + 1;

            if (left >= heapSize) {
                break;
            }

            std::size_t right = left + 1;
            std::size_t largest = left;

            if (right < heapSize &&
                comp(values[largest], values[right])) {
                largest = right;
            }

            if (!comp(values[i], values[largest])) {
                break;
            }

            std::swap(values[i], values[largest]);

            i = largest;
        }
    };


    for (int i = static_cast<int>(n / 2) - 1; i >= 0; --i) {
        downHeap(static_cast<std::size_t>(i), n);
    }

    for (std::size_t end = n; end > 1; --end) {

        std::swap(values[0], values[end - 1]);

        downHeap(0, end - 1);
    }
}