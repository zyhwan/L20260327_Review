#pragma once

class AActor
{
public:
	AActor(int InX = 0, int InY = 0, char InMesh = ' ');
	virtual ~AActor();

	virtual void BeginPlay();
	virtual void Tick();
	virtual void Render();
	inline const int GetZOrder()
	{
		return ZOrder;
	}
	void SetActorLocation(int x, int y);
protected:
	int X;
	int Y;
	int Mesh;
	int ZOrder = 0;
};

