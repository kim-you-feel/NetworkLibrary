#include "SerializeRingBuffer.h"

#define DEFAULT_SIZE 4096

SERIALIZE_RINGBUFFER::SERIALIZE_RINGBUFFER() :
	buffer(new SerializeInfo* [DEFAULT_SIZE + 1]),
	capacity(DEFAULT_SIZE),
	internalSize(DEFAULT_SIZE + 1),
	writeIndex(0),
	readIndex(0)
{
}

SERIALIZE_RINGBUFFER::SERIALIZE_RINGBUFFER(int iBufferSize) :
	buffer(new SerializeInfo* [iBufferSize + 1]),
	capacity(iBufferSize),
	internalSize(iBufferSize + 1),
	writeIndex(0),
	readIndex(0)
{

}

SERIALIZE_RINGBUFFER::~SERIALIZE_RINGBUFFER()
{

}

int SERIALIZE_RINGBUFFER::GetBufferSize()
{
	return capacity;
}

int SERIALIZE_RINGBUFFER::getUseSize()
{
	int size = writeIndex - readIndex;

	// writeIndex가 readIndex보다 뒤에 있는 경우.
	if (size < 0)
	{
		size += internalSize;
	}

	return size;
}

int SERIALIZE_RINGBUFFER::getFreeSize()
{
	return capacity - getUseSize();
}

bool SERIALIZE_RINGBUFFER::Enqueue(SerializeInfo* chpData)
{
	if (getFreeSize() == 0)
	{
		// FULL
		return false;
	}

	int nextIndex = writeIndex;

	buffer[nextIndex++] = chpData;
	nextIndex %= internalSize;

	writeIndex = nextIndex;

	return true;
}

bool SERIALIZE_RINGBUFFER::Dequeue(SerializeInfo*& chpDest)
{
	if (getUseSize() == 0)
	{
		// EMPTY
		return false;
	}

	int nextIndex = readIndex;

	chpDest = buffer[nextIndex++];
	nextIndex %= internalSize;

	readIndex = nextIndex;

	return true;
}

SerializeInfo* SERIALIZE_RINGBUFFER::Peek(int index)
{
	if (getUseSize() == 0 || getUseSize() <= index)
	{
		// EMPTY
		return nullptr;
	}

	return buffer[(readIndex + index) % internalSize];;
}

void SERIALIZE_RINGBUFFER::ClearBuffer(void)
{
	writeIndex = 0;
	readIndex = 0;
}

int SERIALIZE_RINGBUFFER::MoveRear(int iSize)
{
	int nextIndex = writeIndex;
	nextIndex = (nextIndex + iSize) % internalSize;

	writeIndex = nextIndex;
	
	return iSize;
}

int SERIALIZE_RINGBUFFER::MoveFront(int iSize)
{
	int nextIndex = readIndex;
	nextIndex = (nextIndex + iSize) % internalSize;

	readIndex = nextIndex;

	return iSize;
}
