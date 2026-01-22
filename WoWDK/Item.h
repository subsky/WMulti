#ifndef _ITEM_H
#define _ITEM_H

#include "Object.h"
#include "PacketUtilities.h"
#include <vector>
#include "Optional.h"

class Bag;
class Item : public WoWObject
{
public:
    Item();
	uint32 GetCount() const
	{
		return m_itemData.StackCount;
	}
	bool HasItemFlag(uint32 flag) const { return (*m_itemData.DynamicFlags & flag) != 0; }

	uint32 GetPropertySeed() const { return m_itemData.PropertySeed; };
	uint32 GetRandomPropertiesID() const { return m_itemData.RandomPropertiesID; };

	UF::ItemData m_itemData;
protected:

};


class Bag : public Item
{
public:
    Bag();
	uint32 GetSlotCount() const
	{
		return m_containerData.NumSlots;
	};
	WoWGUID GetItem(uint16 index) const
	{
		return m_containerData.Slots[index];
	};
	UF::ContainerData m_containerData;
};

struct ItemPacket
{
	uint32 itemId;
	uint32 randomid;
	uint32 suffix;
};

ByteBuffer& operator >> (ByteBuffer& packet, ItemPacket& li);
ByteBuffer& operator >> (ByteBuffer& packet, ItemInstance& li);
ByteBuffer& operator >> (ByteBuffer& packet, ItemEnchantData& li);
ByteBuffer& operator << (ByteBuffer& packet, ItemInstance const& li);
ByteBuffer& operator<<(ByteBuffer& data, ItemGemData const& itemGemInstanceData);
ByteBuffer& operator>>(ByteBuffer& data, ItemGemData& itemGemInstanceData);

#endif
