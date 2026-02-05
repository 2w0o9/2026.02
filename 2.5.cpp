#include<iostream>
#include<algorithm>

template<typename T>
class LimitValue	{
	private:
		T current_value;
		T max_value;
		T min_value;
	public:
	    LimitValue(T a,T min,T max) :current_value(std::clamp(a,min,max)),min_value(min),max_value(max){};
		
		LimitValue<T> operator=(T b){
			current_value=b;
			clamp_();
			return *this;
		}
		LimitValue<T> operator+=(T c){
			current_value+=c;
			clamp_();
			return *this;
		}
		LimitValue<T> operator-=(T c) {
			current_value-=c;
			clamp_();
			return *this;
		}
		void clamp_(){
			current_value=std::clamp(current_value,min_value,max_value);
		}
		T val(){
		return current_value;
		}
};
int main(){
	LimitValue<int> a(2,5,9);
	
	a+=6;
	std::cout<<"current_value="<<a.val()<<std::endl;
	return 0;
}

