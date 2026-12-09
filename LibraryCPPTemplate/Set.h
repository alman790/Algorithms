#ifndef SET_TEMPLATE_H
#define SET_TEMPLATE_H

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

        Data& getData() const {
            return data;
        }

        void markDeleted() {
            deleted = true;
        }

        bool isDeleted() const {
            return deleted;
        }
    };

public:
    bool insert(const Data& data);

    bool find(const Data& data);

    bool remove(const Data& data);

    size_t size() const;

    bool empty() const;
};


#endif //SET_TEMPLATE_H
