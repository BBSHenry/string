#include <iostream>
#include <cstring>
#include <ctype.h>

namespace Henry{
    class string{
        private:
            char* text;
            int size_;
            
        public:
            static const size_t npos = -1;
			
			size_t size()const noexcept{
				return (size_t)size_;
			}
            
            string(){
                text = nullptr;
                size_ = 0;
            }
        
            string(const char* s):string(s, strlen(s)){
            }
            
            string(const char* s, size_t n){
                text = (char*)malloc(n + 1);
                for(int i = 0; i < n; i++){
                    text[i] = s[i];
                }
                size_ = n;
                text[size_] = '\0';
            }
			
			string(const string& other):string(other.text, other.size_){
			}
            
            size_t find(char c, size_t pos = 0) const noexcept{
                for(int i = pos; i < size_; i++){
                    if(text[i] == c)
                        return i;
                }
                return npos;
            }
            
            ~string(){
                free(text);
            }
    };
}

int main(){
    Henry::string a("wwweabc");
    size_t i = a.find('f');
    if(i == Henry::string::npos){
        std::cout << "not found";
    }
    else
	    std::cout << i;
}