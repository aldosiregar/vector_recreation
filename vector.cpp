#include <iostream>

/**
 * structure for vector items
 */
template <typename items> 
struct Node{
    /**
     * the item
     */
    items data;

    /**
     * pointer to the next node
     */
    Node* next;

    /**
     * pointer to the previous node
     */
    Node* prev;
};

/**
 * class template for the vector
 */
template <typename data> class Vector{
    private:
        /**
         * pointer to the first item in the vector
         */
        Node<data>* first;

        /**
         * pointer to the last item in the vector
         */
        Node<data>* last;

        /**
         * size of the current vector
         */
        int length;


    protected:
        /**
         * retrieve memory location based on index
         */
        Node<data>* retrieve_memory(int index){
            Node<data>* temp = first;
            int current = 0;

            while(current < index){
                temp = temp->next;
                current++;
            }

            return temp;
        }

        /**
         * check index length we request
         */
        bool check_index(int index){
            bool condition = false;
            
            /**
             * if the index is less or as big as the data we have
             */
            if(index <= length){
                condition = true; 
            }
            
            return condition;
        }

        /**
         * get the index from the memory
         * 
         * return : index (int)
         */
        int get_index_from_memory(Node<data>* item){
            Node<data>* temp = first;
            int current = 0;

            /**
             * while the temp not equal of item
             */
            while(temp != item){
                temp = temp->next;
                current++;
            }

            return current;
        }

        int get_lowest_item_index(int start_index){
            int index = start_index;
            int result = start_index;

            Node<data>* temp = retrieve_memory(start_index); 

            data lowest = temp->data;

            for(int i = index; i < length; i++){
                if(lowest > temp->data){
                    result = i;
                    lowest = temp->data;
                }
                temp = temp->next;
            }

            return result;
        }

        /**
         * swap the item based on memory
         */
        void swap_item(Node<data>* first_item, Node<data>* second_item){
            /**
             * get the index of the first index
             */
            int first_index = get_index_from_memory(first_item);

            /**
             * get the index of the second index
             */
            int second_index = get_index_from_memory(second_item);

            /**
             * delete first index item and put new data before the first index
             */
            delete_item(first_index);
            put_before(second_item->data, first_index);

            /**
             * delete second index item and put new data before the second index
             */
            delete_item(second_index);
            put_before(first_item->data, second_index);
        }

        /**
         * put the item based on index
         */
        void put_based_on_index(data item, int index){
            /**
             * if the index is below zero 
             * (mean we deal with putting on 0 index)
             */
            if(index < 0){
                index = 0;

                /**
                 * take node memory before the index
                 */
                Node<data>* before = first->prev;

                /**
                 * take node memory after the index
                 */
                Node<data>* after = first;

                /**
                 * make a new node based on item
                 */
                Node<data>* newnode = new Node<data>{item,after,before};

                /**
                 * next memory of the before and the prev memory
                 * of after is designated as newnode
                 */
                before->next = after->prev = first = newnode;

                length++;
            }
            /**
             * if the index we take is same as the end of the vector
             */
            else if(index == length){
                push_back(item);
            }
            /**
             * if its in between
             */
            else{
                /**
                 * take node memory before the index
                 */
                Node<data>* before = retrieve_memory(index);

                /**
                 * take node memory after the index
                 */
                Node<data>* after = before->next;

                /**
                 * make a new node based on item
                 */
                Node<data>* newnode = new Node<data>{item,after,before};

                /**
                 * next memory of the before and the prev memory
                 * of after is designated as newnode
                 */
                before->next = after->prev = newnode;

                length++;
            }
        }

        /**
         * delete item based on index
         */
        void delete_item(int index){
            /**
             * get the memory we want to delete
             */
            Node<data>* memory = retrieve_memory(index);
            
            /**
             * if memory is the first
             */
            if(memory == first){
                /**
                 * item on last pointer is redirected to first next
                 */
                memory->prev->next = memory->next;

                /**
                 * item on pointer after the first is redirected to last
                 */
                memory->next->prev = memory->prev;

                /**
                 * change the first pointer to after the first
                 */
                first = first->next;

                /**
                 * delete the memory used
                 */
                memory = NULL;

            
                /**
                 * decrease the length size
                 */
                length--;
            }
            /**
             * if the memory is on the last pointer
             */
            else if(memory == last){
                /**
                 * item on pointer before last is redirected to first pointer
                 */
                memory->prev->next = memory->next;
                
                /**
                 * item on pointer first prev is redirected to last prev
                 */
                memory->next->prev = memory->prev;
                
                /**
                 * re memory the last pointer to the last prev
                 */
                last = last->prev;

                /**
                 * free the memory
                 */
                memory = NULL;

                /**
                 * decrease the length size
                 */
                length--;
            }
            /**
             * if the item is in between 
             */
            else{
                /**
                 * item next pointer before memory realocated
                 */
                memory->prev->next = memory->next;
                
                /**
                 * item prev pointer next memory realocated
                 */
                memory->next->prev = memory->prev;

                /**
                 * free the memory
                 */
                memory = NULL;

                /**
                 * decrease the length size
                 */
                length--;
            }
        }

        void selection_sort(){
            for(int i = 0; i < length; i++){
                int lowest = get_lowest_item_index(i);

                std::cout << lowest << std::endl;
                swap_item(retrieve_memory(lowest), retrieve_memory(i));
            }
        }

    public:
        /**
         * shortcut to initiate first variable
         */
        Vector() : first(nullptr), last(nullptr), length(0) {};

        /**
         * add new data to the vector
         */
        void push_back(const data &item){
            /**
             * node 
             */
            Node<data>* newNode;

            /**
             * if vector still empty
             */
            if(!first){
                /**
                 * make new node with item, and two null pointer to next and prev
                 * 
                 * this is the shortcut syntax to do it
                 */
                newNode = new Node<data>{item,nullptr,nullptr};
                
                // this is where we initiate node to the vector, and do 
                // recurrent linked list to the vectors
                first = last = newNode;
                first->next = last;
                first->prev = first;
                last->next = first;
                last->prev = first;
            } 
            /**
             * if the vector alredy filled
             */
            else{
                /**
                 * make new node for the item
                 */
                newNode = new Node<data>{item,first,last};

                /**
                 * change last node memory
                 */
                last->next = first->prev = newNode;
                last = newNode;
            }
            
            length++;
        }

        /**
         * put the item after an designated index
         */
        void put_after(data item,int index){
            if(check_index(index)){
                /**
                 * put the item based on index
                 */
                put_based_on_index(item,index);
            }
            else{
                std::cout << "the index is out of bound" << std::endl;
            }
        }

        /**
         * put the item before an designated index
         */
        void put_before(data item, int index){
            if(check_index(index)){
                /**
                 * put the item based on index
                 */
                put_based_on_index(item,index - 1);
            }
            else{
                std::cout << "the index is out of bound" << std::endl;
            }
        }

        /**
         * retrieve data in the vector
         */
        data retrieve_data(int index){
            Node<data>* result;

            /**
             * check the indext length
             */
            if(check_index(index)){
                result = retrieve_memory(index);
            }
            else{
                std::cout << "the index is out of bound" << std::endl;
            }

            return result->data;
        }

        /**
         * get the length of the vector
         */
        int get_length(){ return length + 1; }

        /**
         * sort the data
         */
        void sort_items(){
            selection_sort();
        }

        /**
         * print all the data in vector, from the front
         */
        void print_forward(){
            Node<data>* current = first;
            int countdown = length;

            while(countdown > 0){
                std::cout << current->data << ' ';
                current = current->next;
                countdown--;
            }
            
            std::cout << std::endl;
        }
        
        /**
         * print the data in vector, from backward
         */
        void print_backward(){
            Node<data>* current = last;
            int countdown = length; 

            while(countdown > 0){
                std::cout << current->data << ' ';
                current = current->prev;
                countdown--;
            }
            
            std::cout << std::endl;
        } 
};

int main(){
    Vector<int>* test = new Vector<int>();

    test->push_back(1);
    test->push_back(3);
    test->push_back(6);
    test->push_back(5);
    test->push_back(0);

    test->print_forward();

    test->sort_items();

    test->print_forward();

    return 0;
}