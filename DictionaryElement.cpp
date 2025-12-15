#include "DictionaryElement.h"
#include <sstream>

DictionaryElement::DictionaryElement() : name("") {}

DictionaryElement::DictionaryElement(const std::string& name) : name(name) {}

DictionaryElement::DictionaryElement(const DictionaryElement& other)
        : name(other.name) {}

DictionaryElement::DictionaryElement(DictionaryElement&& other) noexcept
        : name(std::move(other.name)) {}

DictionaryElement& DictionaryElement::operator=(const DictionaryElement& other) {
    if (this != &other) {
        name = other.name;
    }
    return *this;
}

DictionaryElement& DictionaryElement::operator=(DictionaryElement&& other) noexcept {
    if (this != &other) {
        name = std::move(other.name);
    }
    return *this;
}

std::string DictionaryElement::getName() const {
    return name;
}

void DictionaryElement::setName(const std::string& newName) {
    name = newName;
}

bool DictionaryElement::operator==(const DictionaryElement& other) const {
    return name == other.name;
}

bool DictionaryElement::operator!=(const DictionaryElement& other) const {
    return !(*this == other);
}

bool DictionaryElement::operator<(const DictionaryElement& other) const {
    return name < other.name;
}

DictionaryElement::operator std::string() const {
    return name;
}

std::string DictionaryElement::serialize() const {
    return name + "|" + serializeSpecific();
}

bool DictionaryElement::deserialize(const std::string& data) {
    std::istringstream iss(data);
    std::string token;

    if (!std::getline(iss, token, '|')) {
        return false;
    }

    name = token;

    std::string specificData;
    if (!std::getline(iss, specificData)) {
        return false;
    }

    return deserializeSpecific(specificData);
}