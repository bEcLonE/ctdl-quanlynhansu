#include "Counted.h"

#include <new>

int Counted::_iLive = 0;
int Counted::_iCopiesBeforeFailure = 10;

Counted::Counted() {
	++Counted::_iLive;
}

Counted::Counted(const Counted&) {
	if (Counted::_iCopiesBeforeFailure == 0) {
		throw std::bad_alloc{};
	}
	--Counted::_iCopiesBeforeFailure;
	++Counted::_iLive;
}

Counted::~Counted() {
	--Counted::_iLive;
}
