#include <fstream>
#include <iostream>
#include "World.h"
#include "Actor.h"
#include "Player.h"
#include "Monster.h"
#include "Wall.h"
#include "Goal.h"
#include "Floor.h"
#include "Engine.h"
#include <algorithm>

UWorld::UWorld()
{
}

UWorld::~UWorld()
{
}

void UWorld::Load(std::string MapName)
{
	std::ifstream File(MapName);

	if (!File.is_open())
	{
		std::cout << "파일을 읽지 못함." << std::endl;
		return;
	}

	std::string Line;
	int Y = 0;
	while (!File.eof())
	{
		std::getline(File, Line);
		for (int i = 0; i < Line.length(); ++i)
		{
			switch (Line[i])
			{
			case ' ':
				SpawnActor<AFloor>()->SetActorLocation(i, Y);
				break;
			case 'P':
				SpawnActor<APlayer>()->SetActorLocation(i, Y);
				SpawnActor<AFloor>()->SetActorLocation(i, Y);
				break;
			case 'G':
				SpawnActor<AGoal>()->SetActorLocation(i, Y);
				SpawnActor<AFloor>()->SetActorLocation(i, Y);
				break;
			case '#':
				SpawnActor<AWall>()->SetActorLocation(i, Y);
				SpawnActor<AFloor>()->SetActorLocation(i, Y);
				break;
			case 'M':
				SpawnActor<AMonster>()->SetActorLocation(i, Y);
				SpawnActor<AFloor>()->SetActorLocation(i, Y);
				break;
			}
		}
		++Y;
	}

	//Sort();
	std::sort(Actors.begin(), Actors.end(), [](AActor* A, AActor* B)->int {
		return (A->GetZOrder() < B->GetZOrder()) ? 1 : 0;
		});

}

void UWorld::Sort()
{
	for (int FirstIndex = 0; FirstIndex < Actors.size(); ++FirstIndex)
	{
		for (int SecondIndex = 0; SecondIndex < Actors.size(); ++SecondIndex)
		{
			if (Actors[FirstIndex]->GetZOrder() < Actors[SecondIndex]->GetZOrder())
			{
				auto Temp = Actors[FirstIndex];
				Actors[FirstIndex] = Actors[SecondIndex];
				Actors[SecondIndex] = Temp;
			}
		}
	}
}


void UWorld::Render()
{
	GEngine->Clear();
	for (auto Actor : Actors)
	{
		Actor->Render();
	}
	GEngine->Filp();
}

void UWorld::Tick()
{
	for (auto Actor : Actors)
	{
		Actor->Tick();
	}
}

