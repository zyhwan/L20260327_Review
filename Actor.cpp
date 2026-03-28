#include "Actor.h"
#include "Engine.h"

AActor::AActor(int InX, int InY, char InMesh)
{
	X = InX;
	Y = InY;
	Mesh = InMesh;
	ZOrder = 0;
}

AActor::~AActor()
{

}

void AActor::BeginPlay()
{
}

void AActor::Render()
{
	GEngine->Render(X,Y,Mesh);
}

void AActor::SetActorLocation(int x, int y)
{
	X = x;
	Y = y;
}

void AActor::Tick()
{

}
