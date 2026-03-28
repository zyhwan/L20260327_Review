#include <iostream>
#include "Engine.h"

using namespace std;

int main()
{
	
	GEngine->GetWorld()->Load("MyMaps.txt");
	GEngine->Run();
	GEngine->Term();

	return 0;
}