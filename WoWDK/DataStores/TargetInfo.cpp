#include "TargetInfo.h"
#include "rapidjson/document.h"
#include "rapidjson/filereadstream.h"
#include <string>
#include <vector>
#include <stack>
#include <boost/format.hpp>
#include "../NPCInfo.h"


class Deserializer : public rapidjson::BaseReaderHandler<rapidjson::UTF8<>, Deserializer>
{
public:
    bool ReadMessage(std::string const& fname);

    bool Key(const Ch* str, rapidjson::SizeType length, bool copy);
    bool Null();
    bool Bool(bool b);
    bool Int(int32 i);
    bool Uint(uint32 i);
    bool Int64(int64 i);
    bool Uint64(uint64 i);
    bool Double(double d);
    bool String(const Ch* str, rapidjson::SizeType length, bool copy);
    bool StartObject();
    bool EndObject(rapidjson::SizeType memberCount);
    bool StartArray();
    bool EndArray(rapidjson::SizeType memberCount);

    virtual void* MyValue() { return NULL; };
    virtual bool MyStartObject() { return true; };
    virtual bool MyEndObject(rapidjson::SizeType memberCount) { return true; };
    virtual bool MyStartArray() { return true; };
    virtual bool MyEndArray(rapidjson::SizeType memberCount) { return true; };

    std::vector<std::string> const& GetErrors() const { return _errors; }

protected:

    bool _array = false;
    rapidjson::Reader _reader;
    std::stack<void*> _values;
    std::stack<std::string> _keys;
    std::vector<std::string> _errors;
};

bool Deserializer::ReadMessage(std::string const& fname)
{
    std::string s;
    s = str(boost::format("conf/%s.json") % fname);
    FILE* fp = fopen(s.c_str(), "rb");
    char readBuffer[65535];    
    rapidjson::FileReadStream is(fp, readBuffer, sizeof(readBuffer));
    rapidjson::ParseResult result = _reader.Parse(is, *this);

    return !result.IsError() && _errors.empty();
}

bool Deserializer::Key(const Ch* str, rapidjson::SizeType length, bool copy)
{
    _keys.push(str);
    return true;
}

bool Deserializer::Null()
{
    if (!_array)
    {
        _keys.pop();
    }
    return true;
}
bool Deserializer::Bool(bool b)
{
    void* holder = MyValue();
    if (holder)
    {
        if (_array)
            ((std::vector<bool>*)holder)->push_back(b);
        else
            *(bool*)(holder) = b;
    }
    if (!_array)
        _keys.pop();
    return true;
}

bool Deserializer::Int(int32 i)
{
    void* holder = MyValue();
    if (holder)
    {
        if (_array)
            ((std::vector<int32>*)holder)->push_back(i);
        else
            *(int32*)(holder) = i;
    }
    if (!_array)
        _keys.pop();
    return true;
}

bool Deserializer::Uint(uint32 i)
{
    void* holder = MyValue();
    if (holder)
    {
        if (_array)
            ((std::vector<uint32>*)holder)->push_back(i);
        else
            *(uint32*)(holder) = i;
    }
    if (!_array)
        _keys.pop();
    return true;
}

bool Deserializer::Int64(int64 i)
{
    void* holder = MyValue();
    if (holder)
    {
        if (_array)
            ((std::vector<int64>*)holder)->push_back(i);
        else
            *(int64*)(holder) = i;
    }
    if (!_array)
        _keys.pop();
    return true;
}

bool Deserializer::Uint64(uint64 i)
{
    void* holder = MyValue();
    if (holder)
    {
        if (_array)
            ((std::vector<uint64>*)holder)->push_back(i);
        else
            *(uint64*)(holder) = i;
    }
    if (!_array)
        _keys.pop();
    return true;
}

bool Deserializer::Double(double d)
{
    void* holder = MyValue();
    if (holder)
    {
        if (_array)
            ((std::vector<float>*)holder)->push_back(d);
        else
            *(float*)(holder) = d;
    }
    if (!_array)
        _keys.pop();
    return true;
}

bool Deserializer::String(const Ch* str, rapidjson::SizeType /*length*/, bool /*copy*/)
{
    void* holder = MyValue();
    if (holder)
    {
        if (_array)
            ((std::vector<std::string>*)holder)->push_back(str);
        else
            *(std::string*)(holder) = str;
    }
    if (!_array)
        _keys.pop();
    return true;
}

bool Deserializer::StartObject()
{
    return MyStartObject();
}

bool Deserializer::EndObject(rapidjson::SizeType memberCount)
{
    return MyEndObject(memberCount);
}

bool Deserializer::StartArray()
{
    return MyStartArray();
}

bool Deserializer::EndArray(rapidjson::SizeType memberCount)
{
    return MyEndArray(memberCount);
}



class TargetInfoDeserializer : public Deserializer
{
public:
    virtual void* MyValue()
    {
        const char* str = _keys.top().c_str();
        if (strcmp("type", str) == 0)
            return &((TargetInfo*)_values.top())->type;
        if (strcmp("entry", str) == 0)
            return &((TargetInfo*)_values.top())->entry;
        else if (strcmp("map", str) == 0)
            return &((TargetPos*)_values.top())->map;
        else if (strcmp("x", str) == 0)
            return &((TargetPos*)_values.top())->x;
        else if (strcmp("y", str) == 0)
            return &((TargetPos*)_values.top())->y;
        else if (strcmp("z", str) == 0)
            return &((TargetPos*)_values.top())->z;

        else if (strcmp("camp", str) == 0)
            return &((NpcInfo*)_values.top())->camp;
        else if (strcmp("flags", str) == 0)
            return &((NpcInfo*)_values.top())->flags;
        else if (strcmp("type2", str) == 0)
            return &((NpcInfo*)_values.top())->type2;
        else if (strcmp("subtype", str) == 0)
            return &((NpcInfo*)_values.top())->subtype;

        //arrays below
        else if (strcmp("pos_slot", str) == 0)
            return _values.top();
        else if (strcmp("loot", str) == 0)
            return _values.top();
        else if (strcmp("sells", str) == 0)
            return _values.top();
        return NULL;
    };

    bool MyStartObject()
    {
        _array = false;

        if (_keys.size() == 0)
            return true;
        if (_keys.size() == 1)
            _keys.push("target");

        if (_keys.top().compare("target") == 0)
            _values.push(&target);
        else if (_keys.top().compare("pos") == 0)
        {
            std::vector<TargetPos>* positions = (std::vector<TargetPos>*)_values.top();
            positions->emplace(positions->end());
            _values.push(&*positions->rbegin());
            _keys.push("pos_slot");
        }
        else
            assert(false);

        return true;
    }
    bool MyEndObject(rapidjson::SizeType memberCount)
    {
        if (_keys.size() > 0)
        {
            _values.pop();
            if (_keys.top().compare("target") == 0)
            {
                if (target.flags)
                {
                    if (target.pos.size() == 1)
                    {
                        TargetPos* pos = &(*target.pos.begin());
                        NPCInfoMgr::instance.Add(pos->map, target.camp, target.flags, target.type2, target.subtype, pos->x, pos->y, pos->z, sells.size() ? &sells : NULL);
                    }
                }
                (*(std::map<uint32, TargetInfo>*)_values.top())[target.entry] = (TargetInfo)std::move(target);
                TargetInfo& t = (*(std::map<uint32, TargetInfo>*)_values.top())[target.entry];
                for (std::vector<uint32>::iterator i = loot.begin(); i != loot.end(); i++)
                {
                    QuestDataStore::instance.items[*i].insert(&t);
                }
                loot.clear();
                sells.clear();
                target.flags = 0;
            }
            _keys.pop();

        }
        return true;
    };

    bool MyStartArray()
    {
        if (_array)
            nestedArray = true;
        else
            _array = true;

        if (_keys.size() == 1)
        {
            if (_keys.top().compare("creature") == 0)
                _values.push(&QuestDataStore::instance.creatures);
            else if (_keys.top().compare("object") == 0)
                _values.push(&QuestDataStore::instance.gameObjects);
            else if (_keys.top().compare("item") == 0)
                _values.push(&QuestDataStore::instance.itemTargets);
            _keys.push("target");
           
            return true;
        }

        if (_keys.top().compare("loot") == 0)
            _values.push(&loot);
        else if (_keys.top().compare("sells") == 0)
            _values.push(&sells);
        else if (_keys.top().compare("pos") == 0)
            _values.push(&target.pos);

        return true;
    }

    bool MyEndArray(rapidjson::SizeType /*memberCount*/)
    {
        if (nestedArray)
            nestedArray = false;
        else
            _array = false;
        
        _keys.pop();
        _values.pop();

        return true;
    }

    bool nestedArray = false;
    std::vector<uint32> loot;
    std::vector<uint32> sells;
    NpcInfo target;
    NpcInfo* lastTarget;
};


class QuestDeserializer : public Deserializer
{
public:
    virtual void* MyValue()
    {
        const char* str = _keys.top().c_str();
        if (strcmp("level", str) == 0)
            return &((QuestInfo*)_values.top())->level;
        else if (strcmp("reqLevel", str) == 0)
            return &((QuestInfo*)_values.top())->reqLevel;
        else if (strcmp("prev", str) == 0)
            return &((QuestInfo*)_values.top())->prev;
        else if (strcmp("type", str) == 0)
            return &((TargetInfo*)_values.top())->type;
        else if (strcmp("entry", str) == 0)
            return &((TargetInfo*)_values.top())->entry;

        return NULL;
    };

    bool MyStartObject()
    {
        _array = false;

        if (_keys.size() == 0)
            return true;
        else if (_keys.size() == 1)
        {
            uint32 quest = atol(_keys.top().c_str());
            QuestDataStore::instance.quests.try_emplace(quest, QuestInfo());
            _values.push(&QuestDataStore::instance.quests[quest]);
            return true;
        }
        else if (strcmp("source", _keys.top().c_str()) == 0)
            _values.push(&source);
        else if (strcmp("deliver", _keys.top().c_str()) == 0)
            _values.push(&deliver);
        else
            assert(false);

        return true;
    }
    bool MyEndObject(rapidjson::SizeType memberCount)
    {
        if (_keys.size() == 1)
        {
            ((QuestInfo*)_values.top())->source = source.type == 1 ? &QuestDataStore::instance.creatures[source.entry] : (source.type == 2 ? &QuestDataStore::instance.gameObjects[source.entry] : &QuestDataStore::instance.itemTargets[source.entry]);
            ((QuestInfo*)_values.top())->deliver = deliver.type == 1 ? &QuestDataStore::instance.creatures[deliver.entry] : (deliver.type == 2 ? &QuestDataStore::instance.gameObjects[deliver.entry] : &QuestDataStore::instance.itemTargets[deliver.entry]);
        }

        if (_keys.size() > 0)
        {
            _keys.pop();
            _values.pop();
        }
        return true;
    };

    bool MyStartArray()
    {
        if (_array)
            nestedArray = true;
        else
            _array = true;

        return true;
    }

    bool MyEndArray(rapidjson::SizeType /*memberCount*/)
    {
        if (nestedArray)
            nestedArray = false;
        else
            _array = false;

        _keys.pop();
        _values.pop();

        return true;
    }

    bool nestedArray = false;

    TargetInfo source;
    TargetInfo deliver;
};



NPCInfoMgr NPCInfoMgr::instance;
QuestDataStore QuestDataStore::instance;

QuestDataStore::QuestDataStore()
{
    TargetInfoDeserializer target;
    target.ReadMessage("targetinfo");

    QuestDeserializer quest;
    quest.ReadMessage("quest");
}

