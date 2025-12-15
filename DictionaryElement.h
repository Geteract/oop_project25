#ifndef DICTIONARYELEMENT_H
#define DICTIONARYELEMENT_H

#include <string>

class DictionaryElement {
protected:
    std::string name;

public:
    DictionaryElement();
    explicit DictionaryElement(const std::string& name);
    virtual ~DictionaryElement() = default;

    DictionaryElement(const DictionaryElement& other);
    DictionaryElement(DictionaryElement&& other) noexcept;
    DictionaryElement& operator=(const DictionaryElement& other);
    DictionaryElement& operator=(DictionaryElement&& other) noexcept;

    virtual std::string getName() const final;
    virtual void setName(const std::string& newName);

    bool operator==(const DictionaryElement& other) const;
    bool operator!=(const DictionaryElement& other) const;
    bool operator<(const DictionaryElement& other) const;

    operator std::string() const;

    virtual std::string serialize() const;
    virtual bool deserialize(const std::string& data);

protected:
    virtual std::string serializeSpecific() const = 0;
    virtual bool deserializeSpecific(const std::string& data) = 0;
};

#endif