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
        
            string(const char* s):string(s, strlen(s)){}
            
            string(const char* s, size_t n){
                text = (char*)malloc(n + 1);
                for(int i = 0; i < n; i++){
                    text[i] = s[i];
                }
                size_ = n;
                text[size_] = '\0';
            }
			
			string(const string& str):string(str, 0){}
            
			string(const string& str, size_t pos, size_t len = npos){
				if(len > str.size_ - pos)
					size_ = str.size_ - pos;
				else
					size_ = len;
				text = (char*)malloc(size_ + 1);
				for(int i = 0; i < size_; i++)
					text[i] = str.text[pos + i];
				text[size_] = '\0';
			}
			
			string(size_t n, char c){
				text = (char*)malloc(n + 1);
				size_ = n;
				for(int i = 0; i < n; i++){
					text[i] = c;
				}
				text[size_] = '\0';
			}
			
			size_t find(const string& str, size_t pos = 0){
                return find(str.text, pos, str.size_);
            }
			
			size_t find(const char*s, size_t pos = 0){
                return find(s, pos, strlen(s));
            }
			
			size_t find(const char*s, size_t pos, size_t n)const{
				for(size_t i = pos; (long long)i < (long long)(size_ - n + 1); i++)
					if(memcmp(text + i, s, n) == 0)
						return i;
				return npos;
			}
			
            size_t find(char c, size_t pos = 0) const noexcept{
                for(int i = pos; i < size_; i++){
                    if(text[i] == c)
                        return i;
                }
                return npos;
            }
            
			const char* c_str() const noexcept{
				return text;
			}
			
            ~string(){
                free(text);
            }
    };
}

int main(){
    Henry::string a("wea");
    std::cout << a.find("a", 2, 2);
}