#include <iostream>

int main(){
	int a = 5;
	int &b = a;

	std::cout << b << '\n';
	std::cout << &b << '\n';
}
