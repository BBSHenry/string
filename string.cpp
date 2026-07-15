#include <iostream>
#include <cstring>
#include <ctype.h>

namespace Henry{
    class string{
        private:
            char* text;
            int size;
            
        public:
            static const size_t npos = -1;
            
            string(){
                text = nullptr;
                size = 0;
            }
        
            string(const char* s):string(s, strlen(s)){
            }
            
            string(const char* s, size_t n){
                text = (char*)malloc(n + 1);
                for(int i = 0; i < n; i++){
                    text[i] = s[i];
                }
                size = n;
                text[size] = '\0';
            }
            
            size_t find(char c, size_t pos = 0) const noexcept{
                for(int i = pos; i < size; i++){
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