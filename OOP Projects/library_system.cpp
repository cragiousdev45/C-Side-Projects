#include<iostream>
#include<iomanip>
#include<string>
using namespace std;

const int count=10;

const int MAX_TOKEN=5;

class Book{
    private:
    int id;
    string Title;
    string Author;
    bool is_borrowed;

    void Book_id(){
        static int count=1000;
        count++;
        id=count;
    }
    public:
    Book():Title(""),Author(""),is_borrowed(false),id(0){}
    Book (const string &title,const string &author):Title(title),Author(author){
        is_borrowed=false;
        Book_id();
    }
    bool borrow(){
        if(is_borrowed==false){
            is_borrowed=true;
            return true;
        }
        return false;
    }
    bool return_book(){
        if(is_borrowed==false){
            return false;
        }
        is_borrowed=false;
        return true;
    }
    int get_id()const{
        return id;
    }
    void display_info()const{
        cout<<left<<setw(10)<<get_id()<<left<<setw(10)<<get_Title()<<left<<setw(10)<<get_Author()<<left<<setw(10)<<(is_avaiable()?"TRUE":"FALSE")<<endl;
    }
        string get_Title()const{
        return Title;
    }
    string get_Author()const{
        return Author;
    }
    bool is_avaiable()const{
        if(is_borrowed){
            return false;
        }
        return true;
    }

};
int main(){
    cout<<"Nothing"<<endl;
    return 0;
    
}