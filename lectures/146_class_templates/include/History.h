#ifndef HISTORY_HISTORY_H
#define HISTORY_HISTORY_H

#include <vector>

namespace history::History {

template<typename Type>
class History final
{
public:
    /*
     * Value that remembers its old values.
     * The compiler creates one class for each type that the program uses.
     */
    explicit History(const Type &value)
        : value(value)
    {}

public:
    /*
     * Get the current value.
     */
    [[nodiscard]] const Type &getValue() const
    {
        // expose the value
        return this->value;
    }

    /*
     * Set a new value and keep the one before.
     */
    void setValue(const Type &value)
    {
        // the old value goes to the end of the list
        this->oldValues.push_back(this->value);
        this->value = value;
    }

    /*
     * Go back to the value before the last change.
     * The result is false when there is no old value.
     */
    [[nodiscard]] bool undo()
    {
        // there must be an old value
        if (this->oldValues.empty()) {
            return false;
        }

        // the newest old value is at the end, take it and remove it
        this->value = this->oldValues.back();
        this->oldValues.pop_back();

        // the last change is undone
        return true;
    }

private:
    Type value;                  // current value
    std::vector<Type> oldValues; // values before, the newest one at the end
};

} // namespace history::History

#endif // HISTORY_HISTORY_H
