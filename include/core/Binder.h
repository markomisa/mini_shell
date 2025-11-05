#ifndef BINDER_H
#define BINDER_H

#include "core/Types.h"

class Binder
{
public:
    bool bindIO(Plan& p, BoundIO& io, const PipeEnds* pipes) noexcept;
    Binder() = default;
    ~Binder() = default;
};


#endif