#pragma once

struct SerializeInfo;

class SERIALIZE_RINGBUFFER
{
private:
	SerializeInfo** buffer;
	int capacity;
	int internalSize;

	int writeIndex;
	int readIndex;

public:
	SERIALIZE_RINGBUFFER();
	SERIALIZE_RINGBUFFER(int iBufferSize);
	~SERIALIZE_RINGBUFFER();

	//void Resize();
	int GetBufferSize();
	int getUseSize();
	int getFreeSize();

	bool Enqueue(SerializeInfo* chpData);
	bool Dequeue(SerializeInfo*& chpDest);
	SerializeInfo* Peek(int index);
	void ClearBuffer(void);

	int	MoveRear(int iSize);
	int	MoveFront(int iSize);

	//char* GetFrontBufferPtr(void);
	//char* GetRearBufferPtr(void);

};