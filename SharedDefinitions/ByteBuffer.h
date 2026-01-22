#ifndef _BYTEBUFFER_H
#define _BYTEBUFFER_H

#include "Define.h"
#include <vector>
#include <list>
#include <map>
#include <string>
#if defined( __GNUC__ ) && (__GNUC__ * 10000 + __GNUC_MINOR__ * 100)>=40300
  #include <cstring>
#endif

enum TypeID
{
    TYPEID_OBJECT                 = 0,
    TYPEID_ITEM                   = 1,
    TYPEID_CONTAINER              = 2,
    TYPEID_AZERITE_EMPOWERED_ITEM = 3,
    TYPEID_AZERITE_ITEM           = 4,
    TYPEID_UNIT                   = 5,
    TYPEID_PLAYER                 = 6,
    TYPEID_ACTIVE_PLAYER          = 7,
    TYPEID_GAMEOBJECT             = 8,
    TYPEID_DYNAMICOBJECT          = 9,
    TYPEID_CORPSE                 = 10,
    TYPEID_AREATRIGGER            = 11,
    TYPEID_SCENEOBJECT            = 12,
    TYPEID_CONVERSATION           = 13
};

#define NUM_CLIENT_OBJECT_TYPES             14

enum TypeMask
{
    TYPEMASK_OBJECT                 = 1 << TYPEID_OBJECT,
    TYPEMASK_ITEM                   = 1 << TYPEID_ITEM,
    TYPEMASK_CONTAINER              = 1 << TYPEID_CONTAINER,
    TYPEMASK_AZERITE_EMPOWERED_ITEM = 1 << TYPEID_AZERITE_EMPOWERED_ITEM,
    TYPEMASK_AZERITE_ITEM           = 1 << TYPEID_AZERITE_ITEM,
    TYPEMASK_UNIT                   = 1 << TYPEID_UNIT,
    TYPEMASK_PLAYER                 = 1 << TYPEID_PLAYER,
    TYPEMASK_ACTIVE_PLAYER          = 1 << TYPEID_ACTIVE_PLAYER,
    TYPEMASK_GAMEOBJECT             = 1 << TYPEID_GAMEOBJECT,
    TYPEMASK_DYNAMICOBJECT          = 1 << TYPEID_DYNAMICOBJECT,
    TYPEMASK_CORPSE                 = 1 << TYPEID_CORPSE,
    TYPEMASK_AREATRIGGER            = 1 << TYPEID_AREATRIGGER,
    TYPEMASK_SCENEOBJECT            = 1 << TYPEID_SCENEOBJECT,
    TYPEMASK_CONVERSATION           = 1 << TYPEID_CONVERSATION,
    TYPEMASK_SEER = TYPEMASK_PLAYER | TYPEMASK_UNIT | TYPEMASK_DYNAMICOBJECT
};


enum HighGuid
{
    HighGuid_Null             = 0,
    HighGuid_Uniq             = 1,
    HighGuid_Player           = 2,
    HighGuid_Item             = 3,
    WorldTransaction          = 4,
    HighGuid_StaticDoor       = 5,   //NYI
    HighGuid_Transport        = 6,
    HighGuid_Conversation     = 7,
    HighGuid_Creature         = 8,
    HighGuid_Vehicle          = 9,
    HighGuid_Pet              = 10,
    HighGuid_GameObject       = 11,
    HighGuid_DynamicObject    = 12,
    HighGuid_AreaTrigger      = 13,
    HighGuid_Corpse           = 14,
    HighGuid_LootObject       = 15,
    HighGuid_SceneObject      = 16,
    HighGuid_Scenario         = 17,
    HighGuid_AIGroup          = 18,
    HighGuid_DynamicDoor      = 19,
    HighGuid_ClientActor      = 20,  //NYI
    HighGuid_Vignette         = 21,
    HighGuid_CallForHelp      = 22,
    HighGuid_AIResource       = 23,
    HighGuid_AILock           = 24,
    HighGuid_AILockTicket     = 25,
    HighGuid_ChatChannel      = 26,
    HighGuid_Party            = 27,
    HighGuid_Guild            = 28,
    HighGuid_WowAccount       = 29,
    HighGuid_BNetAccount      = 30,
    HighGuid_GMTask           = 31,
    HighGuid_MobileSession    = 32,  //NYI
    HighGuid_RaidGroup        = 33,
    HighGuid_Spell            = 34,
    HighGuid_Mail             = 35,
    HighGuid_WebObj           = 36,  //NYI
    HighGuid_LFGObject        = 37,  //NYI
    HighGuid_LFGList          = 38,  //NYI
    HighGuid_UserRouter       = 39,
    HighGuid_PVPQueueGroup    = 40,
    HighGuid_UserClient       = 41,
    HighGuid_PetBattle        = 42,  //NYI
    HighGuid_UniqueUserClient = 43,
    HighGuid_BattlePet        = 44,

    HighGuid_CommerceObj      = 45,
    HighGuid_ClientSession    = 46,
    HighGuid_Cast             = 47,
    HighGuid_ClientConnection = 48,
    HighGuid_ClubFinder       = 49,

    HighGuid_Count
};

struct ObjectGuid
{
    typedef uint64 LowType;

    ObjectGuid() : _low(0), _high(0) { }
    ObjectGuid(int value) : _low(value), _high(0) { }
	ObjectGuid(ObjectGuid const& value) :  _low(value._low), _high(value._high) {};

    void SetRawValue(uint64 high, uint64 low) { _high = high; _low = low; }
    void Clear() { _high = 0; _low = 0; }

    HighGuid GetHigh() const { return HighGuid((_high >> 58) & 0x3F); }
    uint32 GetRealmId() const { return uint32((_high >> 42) & 0x1FFF); }
    uint32 GetMapId() const { return uint32((_high >> 29) & 0x1FFF); }
    uint32 GetEntry() const { return uint32((_high >> 6) & 0x7FFFFF); }
    uint32 GetSubType() const { return uint32((_high) & 0x03F); }
    LowType GetCounter() const { return _low & (0x000000FFFFFFFFFF); }

    static LowType GetMaxCounter(HighGuid high)
    {
        return 0x00FFFFFFFFFF;
    }

    uint32 GetMaxCounter() const { return GetMaxCounter(GetHigh()); }

    uint8& operator[](uint32 index)
    {
        return ((uint8*)&_low)[index];
    }

    uint8 const& operator[](uint32 index) const
    {
        return ((uint8 const*)&_low)[index];
    }

    bool IsEmpty()             const { return _low == 0 && _high == 0; }
    bool IsCreature()          const { return GetHigh() == HighGuid_Creature; }
    bool IsPet()               const { return GetHigh() == HighGuid_Pet; }
    bool IsVehicle()           const { return GetHigh() == HighGuid_Vehicle; }
    bool IsCreatureOrPet()     const { return IsCreature() || IsPet(); }
    bool IsCreatureOrVehicle() const { return IsCreature() || IsVehicle(); }
    bool IsAnyTypeCreature()   const { return IsCreature() || IsPet() || IsVehicle(); }
    bool IsPlayer()            const { return !IsEmpty() && GetHigh() == HighGuid_Player; }
    bool IsUnit()              const { return IsAnyTypeCreature() || IsPlayer(); }
    bool IsItem()              const { return GetHigh() == HighGuid_Item; }
    bool IsGameObject()        const { return GetHigh() == HighGuid_GameObject; }
    bool IsDynamicObject()     const { return GetHigh() == HighGuid_DynamicObject; }
    bool IsCorpse()            const { return GetHigh() == HighGuid_Corpse; }
    bool IsAreaTrigger()       const { return GetHigh() == HighGuid_AreaTrigger; }
    bool IsMOTransport()       const { return GetHigh() == HighGuid_Transport; }
    bool IsAnyTypeGameObject() const { return IsGameObject() || IsMOTransport(); }
    bool IsParty()             const { return GetHigh() == HighGuid_Party; }
    bool IsGuild()             const { return GetHigh() == HighGuid_Guild; }
    bool IsSceneObject()       const { return GetHigh() == HighGuid_SceneObject; }
    bool IsConversation()      const { return GetHigh() == HighGuid_Conversation; }

    static TypeID GetTypeId(HighGuid high)
    {
        switch (high)
        {
            case HighGuid_Item:            return TYPEID_ITEM;
            case HighGuid_Creature:
            case HighGuid_Pet:
            case HighGuid_Vehicle:         return TYPEID_UNIT;
            case HighGuid_Player:          return TYPEID_PLAYER;
            case HighGuid_GameObject:
            case HighGuid_Transport:       return TYPEID_GAMEOBJECT;
            case HighGuid_DynamicObject:   return TYPEID_DYNAMICOBJECT;
            case HighGuid_Corpse:          return TYPEID_CORPSE;
            case HighGuid_AreaTrigger:     return TYPEID_AREATRIGGER;
            case HighGuid_SceneObject:     return TYPEID_SCENEOBJECT;
            case HighGuid_Conversation:    return TYPEID_CONVERSATION;
            default:                        return TYPEID_OBJECT;
        }
    }

    TypeID GetTypeId() const { return GetTypeId(GetHigh()); }

    bool operator!() const { return IsEmpty(); }
    bool operator== (ObjectGuid const& guid) const { return _low == guid._low && _high == guid._high; }
    bool operator!= (ObjectGuid const& guid) const { return !(*this == guid); }
    bool operator< (ObjectGuid const& guid) const
    {
        if (_high < guid._high)
            return true;
        else if (_high > guid._high)
            return false;

        return _low < guid._low;
    }
    bool operator> (ObjectGuid const& guid) const
    {
        if (_high > guid._high)
            return true;
        else if (_high < guid._high)
            return false;

        return _low > guid._low;
    }

    static char const* GetTypeName(HighGuid high);
    char const* GetTypeName() const { return !IsEmpty() ? GetTypeName(GetHigh()) : "None"; }
    std::string ToString() const;

    static bool HasEntry(HighGuid high)
    {
        switch (high)
        {
            case HighGuid_GameObject:
            case HighGuid_Creature:
            case HighGuid_Pet:
            case HighGuid_Vehicle:
            default:
                return true;
        }
    }

    bool HasEntry() const { return HasEntry(GetHigh()); }
    ObjectGuid(uint64 high, uint64 low) : _low(low), _high(high) { }

    uint64 _low;
    uint64 _high;
};
typedef ObjectGuid WoWGUID;

struct BNHeader
{
	char id;
	bool haschannel;
	char channel;
	BNHeader() : haschannel(false), channel(0) {};
	BNHeader(char iid, bool hhaschannel, char cchannel) : id(iid), haschannel(hhaschannel), channel(cchannel)
	{
	};
};


class ByteBufferException
{
public:
    ByteBufferException(const char *act, uint32 rp, uint32 wp, uint32 rs, uint32 cs)
    {
        action = act;
        rpos = rp;
        wpos = wp;
        readsize = rs;
        cursize = cs;
    }
    uint32 rpos, wpos, readsize, cursize;
    const char *action;
};

class BitBuffer
{
    public:

        const static size_t DEFAULT_SIZE = 0xFF;

        BitBuffer(): _rpos(0), _wpos(0)
        {
            _storage.reserve(DEFAULT_SIZE);
        }
        BitBuffer(size_t res): _rpos(0), _wpos(0)
        {
            _storage.reserve(res);
        }
        BitBuffer(const BitBuffer &buf): _rpos(buf._rpos), _wpos(buf._wpos), _storage(buf._storage) { }
        BitBuffer(uint8 *buf, int len) : _rpos(0), _wpos(0)
		{
            _storage.reserve(len);
			writeNextBytes(buf, len);			
		};

        void clear()
        {
            _storage.clear();
            _rpos = _wpos = 0;
        }

        void AlignToNextByte()
        {
            _rpos = (_rpos + 7) & ~7;
            _wpos = (_wpos + 7) & ~7;
        }

        inline uint32 read(int numBits)
        {
			uint32 result = 0;
			const unsigned char *buf = (const unsigned char *)contents();
			while (numBits > 0)
			{
				int read = 8 - (_rpos & 7);
				if (read > numBits)
					read = numBits;
				numBits -= read;
				result |= ((uint32)((buf[_rpos >> 3] >> (_rpos & 7)) & ((1 << read) - 1))) << numBits;
				_rpos += read;
			}
			return result;
        }
        inline void write(const char *data, int numBits)
        {
			int afterLen = _wpos + numBits;
			if (_storage.size() < (afterLen / 8) + 1)
                _storage.resize((afterLen / 8) + 1);
			write(data, 0, (char *)contents(), _wpos, numBits);
			_wpos = afterLen;
        }
        inline void write(uint32 data, int numBits)
        {
			int afterLen = _wpos + numBits;
			if (_storage.size() < (afterLen / 8) + 1)
                _storage.resize((afterLen / 8) + 1);
			write((const char *)&data, 0, (char *)contents(), _wpos, numBits);
			_wpos = afterLen;
        }
		static inline void write(const char *source, int spos, char *dest, int dpos, int length)
		{
			while (length > 0)
			{
				int left = (dpos & 7);
				int append = 8 - left;
				if (append > length)
					append = length;
				int sstart = spos + length - 1;
				int sleft = (sstart & 7) + 1;
				char schar = 0;
				if (append <= sleft) 
					schar = (((uint8)(source[sstart >> 3] & ((1 << sleft) - 1))) >> (sleft - append));
				else
					schar = ((source[sstart >> 3] & ((1 << sleft) - 1)) << (append - sleft)) | ((uint8)source[(sstart >> 3) - 1] >> (8 - (append - sleft)));

				dest[dpos >> 3] |= (schar << left);
				//dest[dpos >> 3] |= (schar << (8 - left - append));
				dpos += append;
				length -= append;
            }
		};
        BitBuffer &operator<<(bool value)
        {
			write((const char *)&value, 1);
			return *this;
		}
        BitBuffer &operator<<(uint8 value)
        {
			write((const char *)&value, 8);
            return *this;
        }
        BitBuffer &operator<<(short value)
        {
			write((const char *)&value, 16);
            return *this;
        }
        BitBuffer &operator<<(uint16 value)
        {
			write((const char *)&value, 16);
            return *this;
        }
        BitBuffer &operator<<(int32 value)
        {
			write((const char *)&value, 32);
            return *this;
        }
        BitBuffer &operator<<(uint32 value)
        {
			write((const char *)&value, 32);
            return *this;
        }
        BitBuffer &operator<<(const std::string &value)
        {
			writeNextBytes((uint8 *)value.c_str(), value.length());
            return *this;
        }
        BitBuffer &operator<<(const char *str)
        {
			write(str, (strlen(str) + 1) * 8);
            return *this;
        }

        BitBuffer &operator>>(bool &value)
        {
			value = read(1);
            return *this;
        }
        BitBuffer &operator>>(uint8 &value)
        {
            value = (uint8)read(8);
            return *this;
        }
        BitBuffer &operator>>(uint16 &value)
        {
            value = (uint16)read(16);
            return *this;
        }
        BitBuffer &operator>>(short &value)
        {
            value = (short)read(16);
            return *this;
        }
        BitBuffer &operator>>(int32 &value)
        {
            value = (int32)read(32);;
            return *this;
        }
        BitBuffer &operator>>(uint32 &value)
        {
            value = read(32);
            return *this;
        }
        BitBuffer &operator>>(uint64 &value)
        {
			value = read(32);
            value |= read(32) << 32;
            return *this;
        }
        BitBuffer &operator>>(std::string& value)
        {
            value.clear();
            while (true)
            {
				char c = (char)read(8);
                if (c==0)
                    break;
                value+=c;
            }
            return *this;
        }
        BitBuffer &operator>>(BNHeader &header)
        {
			header.id = read(6);
			*this>>header.haschannel;
			if (header.haschannel)
				header.channel = read(4);
			return *this;
		}
        BitBuffer &operator<<(BNHeader &header)
        {
			write(header.id, 6);
			*this<<header.haschannel;
			if (header.haschannel)
				write(header.channel, 4);
			return *this;
		}

        uint8 operator[](size_t pos)
        {
			uint8 result = 0;
			write((const char *)contents(), pos, (char *)&result, 0, 8);
			return result;
        }

        size_t rpos()
        {
            return _rpos;
        };

        size_t rpos(size_t rpos)
        {
            _rpos = rpos < _storage.capacity() * 8 ? rpos : _storage.capacity() * 8;
            return _rpos;
        };

        size_t wpos()
        {
            return _wpos;
        }

        size_t wpos(size_t wpos)
        {
            _wpos = wpos < _storage.capacity() * 8 ? wpos : _storage.capacity() * 8;
            return _wpos;
        }
        void read(int8 *dest, size_t len)
        {
			readNextBytes((uint8 *)dest, len);
		}
        void readNextBytes(uint8 *dest, size_t len)
        {
            AlignToNextByte();
            if ((_rpos >> 3) + len <= size())
            {
                memcpy(dest, &_storage[_rpos >> 3], len);
            }
            else
            {
                throw ByteBufferException("read-into", _rpos, _wpos, len, size());
            }
            _rpos += len * 8;
        }
        void writeNextBytes(uint8 *source, size_t len)
        {
            AlignToNextByte();
            if (((_wpos >> 3) + len) > size())
				_storage.resize((_wpos >> 3) + len);
			memcpy(&_storage[_wpos >> 3], source, len);
            _wpos += len * 8;
        }

        const uint8 *contents() const { return &_storage[0]; };

        inline size_t size() const { return _storage.size(); };

        void resize(size_t newsize)
        {
            _storage.resize(newsize);
            _rpos = 0;
            _wpos = size();
        };
        void reserve(size_t ressize)
        {
            if (ressize > size()) _storage.reserve(ressize);
        };

    protected:
        size_t _rpos, _wpos;
        std::vector<uint8> _storage;
};



class ByteBuffer
{
    public:
        class error
        {
        };

        const static size_t DEFAULT_SIZE = 0xFF;

        ByteBuffer(): _rpos(0), _wpos(0), _bitpos(8), _curbitval(0)
        {
            _storage.reserve(DEFAULT_SIZE);
        }
        ByteBuffer(size_t res): _rpos(0), _wpos(0), _bitpos(8), _curbitval(0)
        {
            _storage.reserve(res);
        }
		ByteBuffer(const ByteBuffer &buf): _rpos(buf._rpos), _wpos(buf._wpos), _bitpos(buf._bitpos), _curbitval(buf._curbitval), _storage(buf._storage) { }

        void clear()
        {
            _storage.clear();
            _rpos = _wpos = 0;
			_bitpos = 8;
			_curbitval = 0;
        }
        bool HasUnfinishedBitPack() const
        {
            return _bitpos != 8;
        }

        template <typename T> void append(T value)
        {
            append((uint8 *)&value, sizeof(value));
        }
        template <typename T> void put(size_t pos,T value)
        {
            put(pos,(uint8 *)&value,sizeof(value));
        }

        ByteBuffer &operator<<(bool value)
        {
            append<char>((char)value);
            return *this;
        }
        ByteBuffer &operator<<(uint8 value)
        {
            append<uint8>(value);
            return *this;
        }
        ByteBuffer &operator<<(uint16 value)
        {
            append<uint16>(value);
            return *this;
        }
        ByteBuffer &operator<<(int32 value)
        {
            append<int32>(value);
            return *this;
        }
        ByteBuffer &operator<<(uint32 value)
        {
            append<uint32>(value);
            return *this;
        }
        ByteBuffer &operator<<(uint64 value)
        {
            append<uint64>(value);
            return *this;
        }
        ByteBuffer &operator<<(float value)
        {
            append<float>(value);
            return *this;
        }
        ByteBuffer &operator<<(double value)
        {
            append<double>(value);
            return *this;
        }
        ByteBuffer &operator<<(const std::string &value)
        {
            append((uint8 *)value.c_str(), value.length());
            append((uint8)0);
            return *this;
        }
        ByteBuffer &operator<<(const char *str)
        {
            append((uint8 *)str, str ? strlen(str) : 0);
            append((uint8)0);
            return *this;
        }

        ByteBuffer &operator>>(bool &value)
        {
            value = read<char>() > 0 ? true : false;
            return *this;
        }
        ByteBuffer &operator>>(uint8 &value)
        {
            value = read<uint8>();
            return *this;
        }
		ByteBuffer &operator>>(int16 &value)
		{
			value = read<int16>();
			return *this;
		}
		ByteBuffer &operator>>(uint16 &value)
        {
            value = read<uint16>();
            return *this;
        }
        ByteBuffer &operator>>(int32 &value)
        {
            value = read<int32>();
            return *this;
        }
        ByteBuffer &operator>>(uint32 &value)
        {
            value = read<uint32>();
            return *this;
        }
        ByteBuffer &operator>>(uint64 &value)
        {
            value = read<uint64>();
            return *this;
        }
        ByteBuffer& operator>>(int64& value)
        {
            value = read<int64>();
            return *this;
        }
        ByteBuffer &operator>>(float &value)
        {
            value = read<float>();
            return *this;
        }
        ByteBuffer &operator>>(double &value)
        {
            value = read<double>();
            return *this;
        }
        ByteBuffer &operator>>(std::string& value)
        {
            value.clear();
            while (true)
            {
                char c=read<char>();
                if (c==0)
                    break;
                value+=c;
            }
            return *this;
        }

        uint8 operator[](size_t pos)
        {
            return read<uint8>(pos);
        }

        size_t rpos()
        {
            return _rpos;
        };

        size_t rpos(size_t rpos)
        {
            _rpos = rpos < _storage.capacity() ? rpos : _storage.capacity();
            return _rpos;
        };

        size_t wpos()
        {
            return _wpos;
        }

        size_t wpos(size_t wpos)
        {
            _wpos = wpos < _storage.capacity() ? wpos : _storage.capacity();
            return _wpos;
        }

        template <typename T> T read()
        {
            T r=read<T>(_rpos);
            _rpos += sizeof(T);
            return r;
        };
        template <typename T> T read(size_t pos) const
        {
            if(pos + sizeof(T) > size())
                throw ByteBufferException("read", pos, _wpos, sizeof(T), size());
            return *((T*)&_storage[pos]);
        }

        void read(int8 *dest, size_t len)
        {
			read((uint8 *)dest, len);
		}
        void read(uint8 *dest, size_t len)
        {
            if (_rpos + len <= size())
            {
                memcpy(dest, &_storage[_rpos], len);
            }
            else
            {
                throw ByteBufferException("read-into", _rpos, _wpos, len, size());
            }
            _rpos += len;
        }

        const uint8 *contents() const { return &_storage[0]; };

        inline size_t size() const { return _storage.size(); };

        void resize(size_t newsize)
        {
            _storage.resize(newsize);
            _rpos = 0;
            _wpos = size();
        };
        void reserve(size_t ressize)
        {
            if (ressize > size()) _storage.reserve(ressize);
        };

        void append(const std::string& str)
        {
            append((const uint8 *)str.c_str(),str.size() + 1);
        }
        void append(const char *src, size_t cnt)
        {
            return append((const uint8 *)src, cnt);
        }
        void append(const uint8 *src, size_t cnt)
        {
            if (!cnt) return;
            if (_storage.size() < _wpos + cnt)
                _storage.resize(_wpos + cnt);
            memcpy(&_storage[_wpos], src, cnt);
            _wpos += cnt;
        }
        void append(const ByteBuffer& buffer)
        {
            if(buffer.size()) append(buffer.contents(),buffer.size());
        }

        void put(size_t pos, const uint8 *src, size_t cnt)
        {
            memcpy(&_storage[pos], src, cnt);
        }

        void read_string(std::string &str, uint32 length)
        {
            if (!length)
                return ;
			str.reserve(length);
			for(int i = 0; i < length; i ++)
				str += read<char>();
        }

        //! Method for writing strings that have their length sent separately in packet
        //! without null-terminating the string
        void write_string(std::string const& str)
        {
            if (size_t len = str.length())
                append(str.c_str(), len);
        }


        bool ReadBit()
        {
            ++_bitpos;
            if (_bitpos > 7)
            {
                _bitpos = 0;
                _curbitval = read<uint8>();
            }

            return ((_curbitval >> (7-_bitpos)) & 1) != 0;
        }
        uint32 ReadBits(size_t bits)
        {
            uint32 value = 0;
            for (int32 i = bits-1; i >= 0; --i)
                if (ReadBit())
                    value |= (1 << (i));

            return value;
        }
        bool WriteBit(uint32 bit)
        {
            --_bitpos;
            if (bit)
                _curbitval |= (1 << (_bitpos));

            if (_bitpos == 0)
            {
                _bitpos = 8;
                append((uint8 *)&_curbitval, sizeof(_curbitval));
                _curbitval = 0;
            }

            return (bit != 0);
        }
        template <typename T> void WriteBits(T value, size_t bits)
        {
            for (int32 i = bits-1; i >= 0; --i)
                WriteBit((value >> i) & 1);
        }
        void ReadByteSeq(uint8& b)
        {
            if (b != 0)
                b ^= read<uint8>();
        }

        void WriteByteSeq(uint8 b)
        {
            if (b != 0)
                append<uint8>(b ^ 1);
        }


        void ReadGuidMask(uint64 &guid, uint8* maskOrder, uint8 maskCount, uint8 maskPos = 0)
        {
            uint8* guidByte = ((uint8*)&guid);

            for (uint8 i = 0; i < maskCount; i++)
			{
				guidByte[maskOrder[i + maskPos]] = ReadBit();
			}
        }

        void ReadGuidBytes(uint64 &guid, uint8* byteOrder, uint8 byteCount, uint8 bytePos)
        {
            uint8* guidByte = ((uint8*)&guid);

            for (uint8 i = 0; i < byteCount; i++)
                if (guidByte[byteOrder[i + bytePos]])
                    (*this) >> guidByte[byteOrder[i + bytePos]];
        }
        // can be used in SMSG_MONSTER_MOVE opcode
        void appendPackXYZ(float x, float y, float z)
        {
            uint32 packed = 0;
            packed |= ((int)(x / 0.25f) & 0x7FF);
            packed |= ((int)(y / 0.25f) & 0x7FF) << 11;
            packed |= ((int)(z / 0.25f) & 0x3FF) << 22;
            *this << packed;
        }


		void ResetBits()
		{
			_bitpos = 8;
		}
		
         void FlushBits()
        {
            if (_bitpos == 8)
                return;

            append((uint8 *)&_curbitval, sizeof(uint8));
            _curbitval = 0;
            _bitpos = 8;
        }

       void print_storage()
        {
            printf("STORAGE_SIZE: %u\n", size() );
            for(uint32 i = 0; i < size(); i++)
                printf("%u - ", read<uint8>(i) );
            printf("\n");
        }

        void textlike()
        {
            printf("STORAGE_SIZE: %u\n", size() );
            for(uint32 i = 0; i < size(); i++)
                printf("%c", read<uint8>(i) );
            printf("\n");
        }

        void hexlike()
        {
            uint32 j = 1, k = 1;
            printf("STORAGE_SIZE: %u\n", size() );
            for(uint32 i = 0; i < size(); i++)
            {
                if ((i == (j*8)) && ((i != (k*16))))
                {
                    if (read<uint8>(i) < 0x0F)
                    {
                        printf("| 0%X ", read<uint8>(i) );
                    }
                    else
                    {
                        printf("| %X ", read<uint8>(i) );
                    }

                    j++;
                }
                else if (i == (k*16))
                {
                    if (read<uint8>(i) < 0x0F)
                    {
                        printf("\n0%X ", read<uint8>(i) );
                    }
                    else
                    {
                        printf("\n%X ", read<uint8>(i) );
                    }

                    k++;
                    j++;
                }
                else
                {
                    if (read<uint8>(i) < 0x0F)
                    {
                        printf("0%X ", read<uint8>(i) );
                    }
                    else
                    {
                        printf("%X ", read<uint8>(i) );
                    }
                }
            }
            printf("\n");

        }
        
        void print(void)
        {
            uint32 line = 1;
            uint32 countpos = 0;
            printf("STORAGE_SIZE: %u\n", size() );
            printf("|------------------------------------------------|----------------|\r\n");
            printf("|00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F |0123456789ABCDEF|\r\n");
            printf("|------------------------------------------------|----------------|\r\n");
            if (size() > 0)
            {
                printf("|");
                for (uint32 count = 0; count < size(); count++)
                {
                    if (countpos == 16)
                    {
                        countpos = 0;
                        printf("|");
                        for (uint32 a = count-16; a < count; a++)
                        {
                            if ((read<uint8>(a) < 32) || (read<uint8>(a) > 126))
                                printf(".");
                            else
                                printf("%c", read<uint8>(a));
                        }
                        printf("|\r\n");
                        line++;
                        printf("|");
                    }
                    printf("%02x ", read<uint8>(count));

                    // Fix to parse packets with length < OR = to 16 bytes.
                    if (count+1 == size() && size() <= 16)
                    {
                        for (uint32 b = countpos+1; b < 16; b++)
                            printf("   ");

                        printf("|");

                        for (uint32 a = 0; a < size(); a++)
                        {
                            if ((read<uint8>(a) < 32) || (read<uint8>(a) > 126))
                                printf(".");
                            else
                                printf("%c", read<uint8>(a));
                        }

                        for (uint32 c = count; c < 15; c++)
                            printf(" ");

                        printf("|\r\n");
                    }

                    // Fix to parse the last line of the packets when the length is > 16 and its in the last line
                    if (count+1 == size() && size() > 16)
                    {
                        for (uint32 b = countpos+1; b < 16; b++)
                            printf("   ");

                        printf("|");
                        uint16 print = 0;

                        for (uint32 a = line*16 - 16; a < size(); a++)
                        {
                            if ((read<uint8>(a) < 32) || (read<uint8>(a) > 126))
                                printf(".");
                            else
                                printf("%c", read<uint8>(a));
                            print++;
                        }

                        for (uint32 c = print; c < 16; c++)
                            printf(" ");

                        printf("|\r\n");
                    }
                    countpos++;
                }
            }
            printf("-------------------------------------------------------------------\r\n\r\n");
        }

    protected:
        size_t _rpos, _wpos, _bitpos;
        uint8 _curbitval;

        std::vector<uint8> _storage;
};

template <typename T> ByteBuffer &operator<<(ByteBuffer &b, std::vector<T> v)
{
    b << (uint32)v.size();
    for (typename std::vector<T>::iterator i = v.begin(); i != v.end(); i++)
    {
        b << *i;
    }
    return b;
}

template <typename T> ByteBuffer &operator>>(ByteBuffer &b, std::vector<T> &v)
{
    uint32 vsize;
    b >> vsize;
    v.clear();
    while(vsize--)
    {
        T t;
        b >> t;
        v.push_back(t);
    }
    return b;
}

template <typename T> ByteBuffer &operator<<(ByteBuffer &b, std::list<T> v)
{
    b << (uint32)v.size();
    for (typename std::list<T>::iterator i = v.begin(); i != v.end(); i++)
    {
        b << *i;
    }
    return b;
}

template <typename T> ByteBuffer &operator>>(ByteBuffer &b, std::list<T> &v)
{
    uint32 vsize;
    b >> vsize;
    v.clear();
    while(vsize--)
    {
        T t;
        b >> t;
        v.push_back(t);
    }
    return b;
}

template <typename K, typename V> ByteBuffer &operator<<(ByteBuffer &b, std::map<K, V> &m)
{
    b << (uint32)m.size();
    for (typename std::map<K, V>::iterator i = m.begin(); i != m.end(); i++)
    {
        b << i->first << i->second;
    }
    return b;
}

template <typename K, typename V> ByteBuffer &operator>>(ByteBuffer &b, std::map<K, V> &m)
{
    uint32 msize;
    b >> msize;
    m.clear();
    while(msize--)
    {
        K k;
        V v;
        b >> k >> v;
        m.insert(make_pair(k, v));
    }
    return b;
}

inline WoWGUID ReadPackedGuid(ByteBuffer& bb)
{
	WoWGUID guid;
    uint8 mask1, mask2;
    bb >> mask1 >> mask2;
    for(uint8 i=0;i<8;i++)
    if(mask1 & (1<<i) )
		bb >> ((uint8*)&guid._low)[i];
    for(uint8 i=0;i<8;i++)
    if(mask2 & (1<<i) )
		bb >> ((uint8*)&guid._high)[i];
    return guid;
}
inline void WritePackedGuid(ByteBuffer& bb, const WoWGUID &guid)
{
	uint8 mask1 = 0, mask2 = 0;
	for(uint8 i = 0; i < 8; ++i)
	{
		if(((uint8 *)&guid._low)[i] & 0xFF)
			mask1 |= uint8(1 << i);
	}
	for(uint8 i = 0; i < 8; ++i)
	{
		if(((uint8 *)&guid._high)[i] & 0xFF)
			mask2 |= uint8(1 << i);
	}
	bb << mask1 << mask2;
	for(uint8 i = 0; i < 8; ++i)
	{
		if(((uint8 *)&guid._low)[i] & 0xFF)
			bb << uint8(((uint8 *)&guid._low)[i] & 0xFF);
	}
	for(uint8 i = 0; i < 8; ++i)
	{
		if(((uint8 *)&guid._high)[i] & 0xFF)
			bb << uint8(((uint8 *)&guid._high)[i] & 0xFF);
	}
}

inline ByteBuffer &operator<<(ByteBuffer &b, const ObjectGuid &guid)
{
	WritePackedGuid(b, guid);
	return b;
}
inline ByteBuffer &operator>>(ByteBuffer &b, ObjectGuid &guid)
{
	guid = ReadPackedGuid(b);
	return b;
}

#endif
