#ifndef SMARTCONTAINER_H
#define SMARTCONTAINER_H

#include <vector>
#include <algorithm>
#include <functional>
#include <optional>
#include <iterator>
#include <iostream>

template<typename T>
class SmartContainer {
private:
    std::vector<T> elements;

public:
    using ValueType = T;
    using Iterator = typename std::vector<T>::iterator;
    using ConstIterator = typename std::vector<T>::const_iterator;
    using SizeType = typename std::vector<T>::size_type;

    SmartContainer() : elements() {}

    explicit SmartContainer(SizeType initialSize) : elements(initialSize) {}

    SmartContainer(std::initializer_list<T> initList) : elements(initList) {}

    SmartContainer(const SmartContainer&) = default;
    SmartContainer(SmartContainer&&) noexcept = default;
    SmartContainer& operator=(const SmartContainer&) = default;
    SmartContainer& operator=(SmartContainer&&) noexcept = default;

    ~SmartContainer() = default;

    void add(const T& element) {
        elements.push_back(element);
    }

    void add(T&& element) {
        elements.push_back(std::move(element));
    }

    template<typename... Args>
    void emplace(Args&&... args) {
        elements.emplace_back(std::forward<Args>(args)...);
    }

    bool remove(const T& element) {
        auto it = std::find(elements.begin(), elements.end(), element);
        if (it != elements.end()) {
            elements.erase(it);
            return true;
        }
        return false;
    }

    template<typename Predicate>
    bool removeIf(Predicate pred) {
        auto it = std::remove_if(elements.begin(), elements.end(), pred);
        if (it != elements.end()) {
            elements.erase(it, elements.end());
            return true;
        }
        return false;
    }

    template<typename Predicate>
    std::optional<std::reference_wrapper<T>> findIf(Predicate pred) {
        auto it = std::find_if(elements.begin(), elements.end(), pred);
        return (it != elements.end()) ? std::make_optional(std::ref(*it)) : std::nullopt;
    }

    template<typename Predicate>
    std::optional<std::reference_wrapper<const T>> findIf(Predicate pred) const {
        auto it = std::find_if(elements.begin(), elements.end(), pred);
        return (it != elements.end()) ? std::make_optional(std::cref(*it)) : std::nullopt;
    }

    template<typename Predicate>
    SmartContainer<T> filter(Predicate pred) const {
        SmartContainer<T> result;
        std::copy_if(elements.begin(), elements.end(),
                     std::back_inserter(result.elements), pred);
        return result;
    }

    template<typename Transformer>
    auto transform(Transformer trans) const ->
    SmartContainer<decltype(trans(std::declval<T>()))> {

        using ResultType = decltype(trans(std::declval<T>()));
        SmartContainer<ResultType> result;

        for (const auto& elem : elements) {
            result.add(trans(elem));
        }

        return result;
    }

    SizeType size() const { return elements.size(); }

    bool empty() const { return elements.empty(); }

    void clear() { elements.clear(); }

    Iterator begin() { return elements.begin(); }

    Iterator end() { return elements.end(); }

    ConstIterator begin() const { return elements.begin(); }

    ConstIterator end() const { return elements.end(); }

    ConstIterator cbegin() const { return elements.cbegin(); }

    ConstIterator cend() const { return elements.cend(); }

    T& operator[](SizeType index) { return elements[index]; }

    const T& operator[](SizeType index) const { return elements[index]; }

    SmartContainer<T> operator&&(const SmartContainer<T>& other) const {
        SmartContainer<T> result;
        for (const auto& elem : elements) {
            if (std::find(other.elements.begin(), other.elements.end(), elem) !=
                other.elements.end()) {
                result.add(elem);
            }
        }
        return result;
    }

    bool operator==(const SmartContainer<T>& other) const {
        if (elements.size() != other.elements.size()) return false;

        auto sortedThis = elements;
        auto sortedOther = other.elements;
        std::sort(sortedThis.begin(), sortedThis.end());
        std::sort(sortedOther.begin(), sortedOther.end());

        return std::equal(sortedThis.begin(), sortedThis.end(),
                          sortedOther.begin(), sortedOther.end());
    }

    bool operator!=(const SmartContainer<T>& other) const {
        return !(*this == other);
    }

    friend std::ostream& operator<<(std::ostream& os, const SmartContainer& container) {
        for (SizeType i = 0; i < container.size(); ++i) {
            os << i + 1 << ". " << container[i] << "\n";
        }
        return os;
    }
};

#endif