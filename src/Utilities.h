#ifndef UTILITIES_H
#define UTILITIES_H

struct EveryN
{
	unsigned N;
	unsigned remaining;

	explicit EveryN(unsigned N) : N(N), remaining(N) {};

	void reset()
	{
		remaining = N;
	}

	void tick()
	{
		if (remaining > 0)
		{
			--remaining;
		}
	}

	bool ready() const
	{
		return remaining == 0;
	}
};

#endif // UTILITIES_H
