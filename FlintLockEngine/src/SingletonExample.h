#pragma once

class Singleton
{
public:

	static Singleton& Instance()
	{
		static Singleton instance;
		return instance;
	}

	void Func() const {
	}

private:
	Singleton() = default;
};
