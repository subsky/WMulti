/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef TrinityCore_Util_h__
#define TrinityCore_Util_h__


template<uint8 T_size>
struct flag
{
protected:
    uint32 part[T_size];

public:
    flag()
    {
        memset(part, 0, sizeof(uint32) * T_size);
    }

    flag(uint32 first, ...)
    {
        va_list ap;
        part[0] = first;

        va_start(ap, first);
        for (int i = 1; i < T_size; ++i)
            part[i] = va_arg(ap, uint32);
        va_end(ap);
    }

    inline bool operator <(const flag<T_size>& right) const
    {
        for (uint8 i = T_size; i > 0; --i)
        {
            if (part[i - 1] < right.part[i - 1])
                return true;
            else if (part[i - 1] > right.part[i - 1])
                return false;
        }
        return false;
    }

    inline bool operator ==(const flag<T_size>& right) const
    {
        for (uint8 i = 0; i < T_size; ++i)
            if (part[i] != right.part[i])
                return false;
        return true;
    }

    inline bool operator !=(const flag<T_size>& right) const
    {
        return !this->operator ==(right);
    }

    inline flag<T_size>& operator =(const flag<T_size>& right)
    {
        for (uint8 i = 0; i < T_size; ++i)
            part[i] = right.part[i];
        return *this;
    }

    inline flag<T_size> operator &(const flag<T_size>& right) const
    {
        flag<T_size> fl;
        for (uint8 i = 0; i < T_size; ++i)
            fl.part[i] = part[i] & right.part[i];
        return fl;
    }

    inline flag<T_size>& operator &=(const flag<T_size>& right)
    {
        for (uint8 i = 0; i < T_size; ++i)
            part[i] &= right.part[i];
        return *this;
    }

    inline flag<T_size> operator |(const flag<T_size>& right) const
    {
        flag<T_size> fl;
        for (uint8 i = 0; i < T_size; ++i)
            fl.part[i] = part[i] | right.part[i];
        return fl;
    }

    inline flag<T_size>& operator |=(const flag<T_size>& right)
    {
        for (uint8 i = 0; i < T_size; ++i)
            part[i] |= right.part[i];
        return *this;
    }

    inline flag<T_size> operator ~() const
    {
        flag<T_size> fl;
        for (uint8 i = 0; i < T_size; ++i)
            fl.part[i] = ~part[i];
        return fl;
    }

    inline flag<T_size> operator ^(const flag<T_size>& right) const
    {
        flag<T_size> fl;
        for (uint8 i = 0; i < T_size; ++i)
            fl.part[i] = part[i] ^ right.part[i];
        return fl;
    }

    inline flag<T_size>& operator ^=(const flag<T_size>& right)
    {
        for (uint8 i = 0; i < T_size; ++i)
            part[i] ^= right.part[i];
        return *this;
    }

    inline operator bool() const
    {
        for (uint8 i = 0; i < T_size; ++i)
            if (part[i] != 0)
                return true;
        return false;
    }

    inline bool operator !() const
    {
        return !this->operator bool();
    }

    inline uint32& operator [](uint8 el)
    {
        return part[el];
    }

    inline const uint32& operator [](uint8 el) const
    {
        return part[el];
    }
};

typedef flag<3> flag96;
typedef flag<4> flag128;

#endif // TrinityCore_Util_h__
