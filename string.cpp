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
				if(size_ - pos < n)
					return npos;
				for(size_t i = pos; i < size_ - n + 1; i++)
					if(memcmp(text + i, s, n) == 0)
						return i;
			}
			
            size_t find(char c, size_t pos = 0) const noexcept{
                for(int i = pos; i < size_; i++){
                    if(text[i] == c)
                        return i;
                }
                return npos;
            }
			
			size_t rfind(const char* s, size_t pos, size_t n){
				int startPos = pos;
				if(size_ - pos < n)
					startPos = size_ - n;
				for(int i = startPos; i >= 0; i--)
                    if(memcmp(text + i, s, n) == 0)
                        return i;
                return npos;					
			}
			
			const char* c_str() const noexcept{
				return text;
			}
			
			string substr(size_t pos = 0, size_t len = npos)const{
				string res;
				if(pos == size_)
					return res;
				res.size_ = len;
				if(size_ - pos < len)
					res.size_ = size_ - pos;
				res.text = (char*)malloc(res.size_ + 1);
				for(int i = pos; i < pos + res.size_; i++)
					res.text[i - pos] = text[i];
				res.text[res.size_] = '\0';
				return res;
			}
			
			string (size_t n, char c){
			    text = (char*)malloc(n*sizeof(char)+1);
                for(size_t i = 0; i < n; i++)
                    text[i] = c;
                size_ = n;
                text[size_] = '\0';				
			}
			
			size_t length() const noexcept{
				return size_;
			}
			
			string& operator=(const string&str){
				free(text);
				text = (char*)malloc(str.size_);
				for(int i = 0; i <= str.size_; i++)
					text[i] = str.text[i];
				size_ = str.size_;
				return *this;
			}
			
			
			void swap(string& str){
				char* cpyText = text;
				int cpySize = size_;
				text = str.text;
				size_ = str.size_;
				str.text = cpyText;
				str.size_ = cpySize;
			}

            ~string(){
                free(text);
            }
    };
	
	string operator+(const string&lhs, const string&rhs){
		char* tempText = (char*)malloc(lhs.size() + rhs.size() + 1);
		tempText = strcat(lhs.c_str(), rhs.c_str());
        string res = (tempText);
		return res;
	}
}

int main(){
    Henry::string a("wea");
    Henry::string b("hehe");
    Henry::string c = a.substr(0,2);
    int d = b.rfind("eh", 2, 2);
    std::cout << d;
}