#include <iostream>
using namespace std;

struct node
{
   int data {};
   node * next {};
   node * prev {} ; // uniform initialization 
   node(int val) : data(val) {}
};

class DLL{
private:
    node * head ; 
    node * tail ; 
    int length {};
    void link(node* first , node* second){ // Time O(1), Space O(1)
        if (first)
            first->next = second;
        if (second)
            second->prev = first;
    }
    void embed_after(node *node_before , int val){  // Time O(1), Space O(1)
        node* middle = new node(val);
        length++;
        node * node_after = node_before->next;
        link(node_before,middle);
        link(middle,node_after);
    }
    node * delete_and_link(node * to_delete){  // Time O(1), Space O(1)
        node * ret = to_delete->prev;
        link(to_delete->prev , to_delete->next);
        delete to_delete;
        length--;
        return ret ; 
    }
public:
    DLL() : head(nullptr), tail(nullptr), length(0) {
    }
    ~DLL(){
        while (head)
        {
            node* temp = head;
            head = head->next;
            delete temp;
        }        
        length = 0 ;
        head = tail = nullptr;
    }
    
    void insert_front(int val){  // Time O(1), Space O(1)
        node *nw = new node(val);
        if (!head)
        {
            head = tail = nw;
        }
        else{
            link(nw,head);
            head = nw ; 
        }
        length++;
    }
    void insert_last(int val){  // Time O(1), Space O(1)
        if (!head)
            insert_front(val);
        else{
        node *nw = new node(val);
        link(tail,nw);
        length++;
        tail = nw ; 
    }
    }
    int delete_front(){  // Time O(1), Space O(1)
        if (!head)
            return -1;
        if (head==tail)
        {
            node*p = head; 
            int x =p->data;
            delete p ;
            head = tail = nullptr;
            length--;
            return x; 
        }
        node* p = head ; 
        head = head->next;
        head->prev = nullptr;
        int x =p->data;
        delete p;
        length--;
        return x ;
    }
    int delete_last(){  // Time O(1), Space O(1)
        if (!head || !tail)
        {
            return -1 ; 
        }
        if (head==tail)
        {
            node*p = head; 
            int x =p->data;
            delete p ;
            head = tail = nullptr;
            length--;
            return x; 
        }
        node *p = tail ; 
        tail=tail->prev;
        tail->next=nullptr;
        int x = p->data;
        delete p ; 
        length--;
        return x ;
    }
    void insert_sorted(int val){  // Time O(1), Space O(1)
        if (!head || head->data >= val)
        {
            insert_front(val);
            return ; 
        }
        else if (tail->data <= val )
        {
            insert_last(val);
            return;
        }
        else {
            node *p = head;
            while (p->next && p->next->data < val)
            {
                p=p->next;
            }
            embed_after(p, val);
        }      
        
    } 

    void print(){  // Time O(n), Space O(1)
        node* p = head ; 
        while (p)
        {
            cout << p->data << " ";
            p = p->next;
        }
        cout << endl ;
    }
    void print_reversed(){  // Time O(n), Space O(1)
        node* p = tail ; 
        while (p)
        {
            cout << p->data << " ";
            p = p->prev;
        }
        cout << endl ;
    }

    void move_to_end(int val ){
        if (!head || !head->next) return;
        node * p = head;
        while (p)
        {
            if (p->data==val)
            {
                break; 
            }
            p=p->next;
        }
        if (!p || p == tail) return;
        
        if (p==head)
        {
               node * to_move = head; 
               head = head->next;
               head->prev=nullptr;
               to_move->next=nullptr;
               link(tail,to_move);
               tail = to_move;
               
        }else{
            node * prv = p->prev; 
            node * nex = p->next;
            p->next= nullptr;
            p->prev=nullptr;
            link(prv,nex);
            link(tail , p );
            tail = p ; 
        }
  
     }
     
     

     int size() {
        return length;
    }

    bool is_empty(){
        return length ==0 ; 
    }

    bool contains(int val){
        if (!head )
        {
            return false;
        }
        for (node * p = head; p ; p=p->next)
        {
            if (p->data==val)
            {
                return true;
            }
        }
        return false;
    }

    node* find(int val){
        if (!head )
        {
            return nullptr;
        }
        for (node * p = head; p ; p=p->next)
        {
            if (p->data==val)
            {
                return p ;
            }
        }
        return nullptr;
    }

    int get(int index){
        if (!head )
        {
            return-1;
        }
        int i = 1 ; 
        for (node * p = head; p ; p=p->next)
        {
            if (i == index)
            {
                return p->data ;
            }
            i++;
        }
        return -1;
    }

    void delete_at(int index){
        if (!head || !head->next)
        {
            return ;
        }
        int i = 0 ; 
        for (node * p = head; p ; p=p->next)
        {
            if (i == index)
            {
                if (p==head )
                {
                    delete_front();
                }
                else if (p==tail)
                {
                    delete_last();
                }
                else{
                
                delete_and_link(p);
                return;}
        }
            i++;
        }
    }

    void insert_at(int index, int val){
        if (!head || !head->next)
        {
            return ;
        }
        int i = 0 ; 
        if (index==0)
        {
            insert_front(val);return;
        }
        if (index==length)
        {
            insert_last(val);return;
        }
        for (node * p = head; p ; p=p->next)
        {
            if (i == index)
            {
                embed_after(p,val);
                return ;
            }
            i++;
        }
    }

    int len(){
        return length;
    }
    // Dr Mostafa Saad HomeWork

    void delete_node_with_key(int val){  // Time O(n), Space O(1)
        if (!head)
        {
            return ; 
        }
        if (head == tail )
        {
            delete_front();
            return ; 
        }
        node *p = head;
        while (p)
        {
            if (p->data == val )
            {
                if (p==head)
                {
                    delete_front();
                    break;
                }
                else if (p==tail)
                {
                    delete_last();
                    break;
                }else{
                    delete_and_link(p); 
                    break;
                }
            }
            p=p->next;
        }
               
    }


    void delete_all_nodes_with_key(int val){  // Time O(n), Space O(1)
        if (!head)
        {
            return ; 
        }
        if (head == tail )
        {
            delete_front();
            return ; 
        }
        node *p = head;
        node * nex_p = nullptr;
        while (p)
        {
            nex_p = p->next;
            if (p->data == val )
            {
                if (p==head)
                {
                    delete_front();
                }
                else if (p==tail)
                {
                    delete_last();
                }else{
                    delete_and_link(p);
                }
            }
            p=nex_p;
        }

    }

    void delete_duplicates(){  // Time O(n^2), Space O(1)
        if (!head || !head->next) return;
        for (node * p = head; p && p->next ; p = p->next)
        {
            node * curr = p->next;
            while (curr)
            { 
               node* next_to_process = curr->next;
               if (curr->data == p->data )
               {
                    if (curr == head)
                    {
                        delete_front();
                    }
                    
                    if (curr == tail )
                    {
                        delete_last();
                    }else{
                        delete_and_link(curr);
                    }
                    
               }
                curr = next_to_process;
            }
        }        
    }

    void Delete_Even_pos(){
        if (!head || !head->next)
        {
            return ; 
        }
        
        for (node * cur = head ; cur && cur->next ; cur = cur->next)
        {
           delete_and_link(cur->next);
           if (!cur->next)
           {
            tail = cur;
           }
           
        }       
    }

    void Delete_ODD_pos(){
        if (!head || !head->next)
        {
            return ; 
        }
        insert_front(-5052161); // dummy head 
        
        for (node * cur = head ; cur && cur->next ; cur = cur->next)
        {
           delete_and_link(cur->next);
           if (!cur->next)
           {
            tail = cur;
           }
        }       
        delete_front();
    }

    bool is_palindrom(){
        if (!head)
        {
            return false ;
        }

        node * front = head ;
        node * back = tail ; 
        bool is_pali = true ; 
        while (front != back && front->prev != back )
        {
            if (front->data!=back->data)
            {
                is_pali = false;
                break ; 
            }
            front=front->next;
            back=back->prev;
        }
        
        return is_pali ? 1 : 0 ; 
    }


    int find_middle(){ // first Approach using length
        if (length % 2 == 0 )
        {
            return get(length/2);
        }else{
            return get((length/2 )+ 1 );
        }
    }

    int find_mid(){ // second approach without using length 
        if (!head)
        {
            return false ;
        }

        node * front = head ;
        node * back = tail ; 
        while (front != back && front->prev != back )
        {
            front=front->next;
            back=back->prev;
        }
        return front->data;
    }

    int find_mid2(){ // this is using the next pointer only 
        if (!head)
        {
            return false ;
        }
        node * fast = head ; 
        node * slow = head; 
        while (fast->next )
        {
            fast = fast->next->next;
            slow = slow->next;
        }
        
        return slow->data;
    }
   
    void swap_K_nodes(int k ){
        if (!head||k < 1 || k > length) return ; 
        if (length == 2 * k - 1 ) return ; 
        
        node * front = head; 
        node * back = tail ; 
        for (int i = 1; i < k; i++)
        {
            front = front->next;
            back  = back->prev;
        }
        // if they equals tail and head 
        if (front == head && back == tail )
        {
            node* n_head = head->next;
            node* p_tail = tail->prev;

            link(back, n_head );
            link(p_tail,front);

            front->next =nullptr;
            back->prev=nullptr;

            head = back;
            tail = front;
            return;
        }
        // if adjecant 
        if (front->next == back)
        {
            node * pfront = front->prev;
            node * fback = back->next;

            link(pfront , back );
            link(back , front);
            link(front,fback);
            return ; 
        }
        // general case 
            node* fprev = front->prev;
            node* fnext = front->next;
            node* bprev = back->prev;
            node* bnext = back->next;

            link(fprev, back);
            link(back, fnext);

            link(bprev, front);
            link(front, bnext);
        
    }

    void reverse(){
        if (!head || !head->next) return;

        node * curr = head ; 
        node * temp = nullptr;

        while (curr)
        {
            temp = curr->next;
            curr->next = curr->prev;
            curr->prev = temp ; 
            temp = curr ;
            curr = curr->prev;
        }
        tail = head ; 
        head = temp ; 
     }


    void merge_2sorted_lists(DLL &other){
        if (!head)
        {
            return;
        }

        node * cur= head ;
        node * ocur =other.head;
        node * curnex = nullptr;
        node * ocurnex =nullptr;


        while (cur || ocur)
        {
            if (!cur->next && ocur->next)
            {
                 link(ocur,ocur->next);
                break ;
            }
            else if (cur->next && !ocur->next){
                link(cur,cur->next);
                break ;
            }
            
            curnex = cur->next;
            ocurnex = ocur->next;
            link(cur , ocur);
            link(ocur,curnex);
            cur = curnex;
            ocur=ocurnex;
        }
        length += other.length;
        other.head = nullptr;
        other.length = 0; 
    }

};


int main(){
    DLL dl ;
    dl.insert_front(50);
    dl.insert_last(51);
    dl.insert_sorted(55);
    dl.insert_sorted(55);
    dl.insert_sorted(55);
    dl.insert_sorted(55);
    dl.insert_last(52);
    dl.insert_last(53);
    dl.insert_last(54);
    dl.delete_duplicates();
    dl.insert_sorted(55);
    dl.insert_sorted(55);
    dl.insert_sorted(55);
    // dl.insert_sorted(55);
    dl.insert_sorted(55);
    dl.insert_sorted(53);
    dl.insert_sorted(49);
    dl.print();
    dl.delete_duplicates();
    dl.print();
    dl.move_to_end(49);
    dl.print();
    dl.move_to_end(55);
    dl.insert_front(523);
    dl.print();
    dl.reverse();
    dl.print();
    dl.Delete_ODD_pos();
    dl.print();
    dl.insert_front(530);
    dl.insert_front(530);
    dl.insert_front(530);
    dl.print();
    dl.swap_K_nodes(6);
    cout << dl.len() << endl ;
    dl.print();
    DLL d;
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(1);
    d.insert_sorted(506);

    dl.merge_2sorted_lists(d);
    dl.print();

}   