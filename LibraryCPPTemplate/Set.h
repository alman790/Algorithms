#ifndef SET_TEMPLATE_H
#define SET_TEMPLATE_H

#include "vector.h"

template <typename Data>
class Set {
private:
    class Item {
    private:
        Data data{};
        bool deleted = false;

    public:

        Item() = default;

        Item(const Data& data) : data(data) {}

        const Data& getData() const {
            return data;
        }

        void markDeleted() {
            deleted = true;
        }

        bool isDeleted() const {
            return deleted;
        }
    };

    typedef  Vector<Item> Items;

    class Segment {
    private:
        Items items;
        bool active = false;
        size_t deletedCount = 0;

    public:
        
        Segment() = default;

        Segment(const Items& items, bool active) : items(items), active(active), deletedCount(0) {}

        Items& getItems() {
            return items;
        }

        const Items& getItems() const {
            return items;
        }

        bool isActive() const {
            return active;
        }

        void changeActive() {
            this->active = !active;
        }

        size_t getDeletedCount() const {
            return deletedCount;
        }

        bool remove(size_t index) {
            if (items.get(index).isDeleted()) return false;

            items.get(index).markDeleted();
            deletedCount++;

            return true;
        }

    };

    typedef  Vector<Segment> Segments;

    Segments white;
    Segments black;

    size_t count = 0;

    void merge(const Items& first, const Items& second, Items& result) {

        result.resize(first.size() + second.size());

        size_t i = 0, j = 0, k = 0;

        while (i < first.size() && j < second.size()) {
            if (first.get(i).getData() <= second.get(j).getData()) {
                result.set(k, first.get(i));
                i++;
                k++;
            } else {
                result.set(k, second.get(j));
                j++;
                k++;
            }
        }

        while (i < first.size()) {
            result.set(k, first.get(i));
            i++;
            k++;
        }

        while (j < second.size()) {
            result.set(k, second.get(j));
            j++;
            k++;
        }
    }

public:
    bool insert(const Data& data);

    bool find(const Data& data);

    bool remove(const Data& data);

    size_t size() const;

    bool empty() const;
};


#endif //SET_TEMPLATE_H
