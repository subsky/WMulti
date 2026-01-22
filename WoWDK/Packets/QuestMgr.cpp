#include "../stdafx.h"
#include "QuestMgr.h"
#include "SharedDefines.h"
#include "../Game.h"
#include "../Transport.h"

QuestMgr::QuestMgr(CGame &game) : m_game(game)
{
}


QuestMgr::~QuestMgr(void)
{

}

void QuestMgr::RegisterMessageHandler(CGame &game)
{
	//game.RegisterMessageHandler(SMSG_QUEST_POI_QUERY_RESPONSE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestPoiQueryResponse));
	game.RegisterMessageHandler(SMSG_QUERY_QUEST_INFO_RESPONSE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestQueryResponse));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_QUEST_DETAILS, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverDetail));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_STATUS, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverStatus));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_STATUS_MULTIPLE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverStatusMultiple));
	game.RegisterMessageHandler(SMSG_QUEST_COMPLETION_NPC_RESPONSE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestCompletionNpcResponse));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_QUEST_COMPLETE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverQuestComplete));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_OFFER_REWARD_MESSAGE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverOfferReward));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_QUEST_FAILED, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverQuestFailed));
	game.RegisterMessageHandler(SMSG_QUEST_UPDATE_ADD_CREDIT, this, static_cast<MessageFunc>(&QuestMgr::OnQuestUpdateAddCredit));
	//game.RegisterMessageHandler(SMSG_CLEAR_QUEST_COMPLETED_BITS, this, static_cast<MessageFunc>(&QuestMgr::OnClearQuestCompletedBits));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_QUEST_LIST_MESSAGE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverQuestList));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_REQUEST_ITEMS, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverRequestItems));
	game.RegisterMessageHandler(SMSG_QUEST_UPDATE_COMPLETE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestUpdateComplete));
	game.RegisterMessageHandler(SMSG_QUEST_UPDATE_ADD_CREDIT_SIMPLE, this, static_cast<MessageFunc>(&QuestMgr::OnQuestUpdateAddCreditSimple));
	game.RegisterMessageHandler(SMSG_QUEST_PUSH_RESULT, this, static_cast<MessageFunc>(&QuestMgr::OnQuestPushResult));
	//game.RegisterMessageHandler(SMSG_SET_QUEST_COMPLETED_BIT, this, static_cast<MessageFunc>(&QuestMgr::OnSetQuestCompletedBit));
	//game.RegisterMessageHandler(SMSG_CLEAR_QUEST_COMPLETED_BITS, this, static_cast<MessageFunc>(&QuestMgr::OnSetQuestCompletedBit));
	game.RegisterMessageHandler(SMSG_QUEST_GIVER_INVALID_QUEST, this, static_cast<MessageFunc>(&QuestMgr::OnQuestGiverInvalidQuest));
	game.RegisterMessageHandler(SMSG_DAILY_QUESTS_RESET, this, static_cast<MessageFunc>(&QuestMgr::OnDailyQuestReset));
	game.RegisterMessageHandler(SMSG_QUEST_CONFIRM_ACCEPT, this, static_cast<MessageFunc>(&QuestMgr::OnQuestConfirmAccept));
	
}

void QuestMgr::StartSession(const WoWGUID& npc)
{
	if (npc.IsCreature() && m_game.m_object.IsNpcHasFlag(npc, UNIT_NPC_FLAG_GOSSIP))
	{
		do {
			ByteBuffer packet;
			WritePackedGuid(packet, npc);
			m_game.m_action.Reset(CActionState::_QUEST_SESSION);
			m_game.SendPacket(CMSG_TALK_TO_GOSSIP, packet);
			if (!m_game.m_action.Lock())//not found the option
				return;
			if (m_game.m_action.m_nMagic == 0)
			{

				m_game.SendPacket(CMSG_CLOSE_INTERACTION, packet);
				return;
			}
			else if (m_game.m_action.m_nMagic == EQUIP_ERR_INV_FULL)
			{
				if (!m_game.m_player.m_itemmanager.MakeSpace())
					m_game.SellAndReturn();
			}
			m_game.m_questMgr.UpdateState();
		} while (1);
	}
	else if (!npc.IsCreature() || m_game.m_object.IsNpcHasFlag(npc, UNIT_NPC_FLAG_QUESTGIVER))
	{
		ByteBuffer packet;
		packet << npc;
		m_game.m_action.Reset(CActionState::_QUEST_SESSION);
		if (npc.IsCreature())
			m_game.SendPacket(CMSG_QUEST_GIVER_HELLO, packet);
		else if (npc.IsGameObject())
			m_game.OpenGameObject(npc, CActionState::_QUEST_SESSION, false);
		if (m_game.m_action.Lock())
		{
			m_game.SendPacket(CMSG_CLOSE_INTERACTION, packet);
			m_game.m_questMgr.UpdateState();
			if (m_game.m_action.m_nMagic == EQUIP_ERR_INV_FULL)
			{
				if (!m_game.m_player.m_itemmanager.MakeSpace())
					m_game.SellAndReturn();
			}

		}
	}
	else
	{
		m_game.Log(2, _T("Unknown monster/npc status"));
		Sleep(100);
	}
}
void QuestMgr::QueryQuestNoWait(uint32 questId)
{
	WoWGUID npc;
	ByteBuffer packet;
	packet << questId << npc;
	m_game.SendPacket(CMSG_QUERY_QUEST_INFO, packet);
}
bool QuestMgr::QueryQuest(const WoWGUID &npc, uint32 questId)
{
	if (questId == 0)
		return true;
	ByteBuffer packet;
	packet << questId << npc;
	m_game.m_action.Reset(CActionState::_QUEST_QUERY, questId);
	m_game.SendPacket(CMSG_QUERY_QUEST_INFO, packet);
	return m_game.m_action.Lock() && m_game.m_action.m_nMagic;
}
bool QuestMgr::AcceptQuest(const WoWGUID &npc, uint32 quest)
{
 	ByteBuffer packet;
	packet << npc << quest;
	packet.WriteBit(0);//StartCheat
	packet.FlushBits();
	m_game.m_action.Reset(CActionState::_QUEST_ACCEPT, quest);
	m_game.m_action.m_nMagicGuid = npc;
	m_game.SendPacket(CMSG_QUEST_GIVER_ACCEPT_QUEST, packet);
	return true;
}
bool QuestMgr::CompleteQuest(const WoWGUID &npc, uint32 quest)
{
  	ByteBuffer packet;
	packet << npc << quest;
	packet.WriteBit(0);//FromScript
	packet.FlushBits();
	m_game.SendPacket(CMSG_QUEST_GIVER_COMPLETE_QUEST, packet);
	return true;
}
bool QuestMgr::RequestReward(const WoWGUID& npc, uint32 quest)
{
	ByteBuffer packet;
	packet << npc << quest;
	m_game.SendPacket(CMSG_QUEST_GIVER_REQUEST_REWARD, packet);
	return true;
}

enum class LootItemType : uint8
{
	Item = 0,
	Currency = 1
};
bool QuestMgr::ChooseReward(const WoWGUID& npc, uint32 quest, uint32 item)
{
  	ByteBuffer packet;
	ItemInstance instance;
	instance.ItemID = item;
	packet << npc << quest;
	packet.WriteBits((uint32)LootItemType::Item, 2);
	packet.FlushBits();
	packet << instance;
	packet << (uint32)0;//Quantity
	m_game.m_action.Reset(CActionState::_QUEST_SESSION, (m_game.m_questMgr.nextQuests.find(quest) == m_game.m_questMgr.nextQuests.end()
															|| m_game.m_questMgr.quests.find(m_game.m_questMgr.nextQuests[quest]) == m_game.m_questMgr.quests.end())//if has next quest, will accept that quest and unlock
														&& DBStore::g_instance.m_QuestV2Store.HasRecord(quest) ? DBStore::g_instance.m_QuestV2Store[quest]->UniqueBitFlag - 1 : 0);
	m_game.SendPacket(CMSG_QUEST_GIVER_CHOOSE_REWARD, packet);
	//return m_game.m_action.Lock();
	return true;
}

bool QuestMgr::AbandonQuest(uint8 slot, uint32 questId)
{
	ByteBuffer packet;
	packet << slot;//Quantity
	m_game.m_action.Reset(CActionState::_QUEST_REMOVE, questId);
	m_game.SendPacket(CMSG_QUEST_LOG_REMOVE_QUEST, packet);
	return m_game.m_action.Lock();
}


ByteBuffer& operator>>(ByteBuffer& data, QuestPOIData& questPOIData)
{
	data >> int32(questPOIData.QuestID);
	uint32 size;
	data >> size;

	for (uint32 i = 0; i < size; i++)
	{
		QuestPOIBlobData questPOIBlobData;
		data >> int32(questPOIBlobData.BlobIndex);
		data >> int32(questPOIBlobData.ObjectiveIndex);
		data >> int32(questPOIBlobData.QuestObjectiveID);
		data >> int32(questPOIBlobData.QuestObjectID);
		data >> int32(questPOIBlobData.MapID);
		data >> int32(questPOIBlobData.UiMapID);
		data >> int32(questPOIBlobData.Priority);
		data >> int32(questPOIBlobData.Flags);
		data >> int32(questPOIBlobData.WorldEffectID);
		data >> int32(questPOIBlobData.PlayerConditionID);
		data >> int32(questPOIBlobData.SpawnTrackingID);
		uint32 statSize;
		data >> statSize;
		for (uint32 j = 0; j < statSize; j++)
		{
			QuestPOIBlobPoint questPOIBlobPoint;
			data >> int32(questPOIBlobPoint.X);
			data >> int32(questPOIBlobPoint.Y);
			questPOIBlobData.QuestPOIBlobPointStats.push_back(questPOIBlobPoint);
		}
		questPOIBlobData.AlwaysAllowMergingBlobs = data.ReadBit();
		data.ResetBits();

		questPOIData.QuestPOIBlobDataStats.push_back(questPOIBlobData);
	}
	return data;
}
void QuestMgr::OnQuestPoiQueryResponse(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 NumPOIs, count;
	packet >> NumPOIs >> count;
    for (uint32 i = 0; i < count; ++i)
    {
		QuestPOIData data;
		packet >> data;
    }
}

void QuestMgr::OnQuestQueryResponse(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 questId;
	packet >> questId;
	bool hasData = packet.ReadBit();
	if (!hasData)
	{
		if (m_game.m_action.m_nMagic == questId)
			m_game.m_action.Unlock(CActionState::_QUEST_QUERY, 0);
		return;
	}
	packet.ResetBits();

	sQuestInfo info;
	packet >> info.QuestID >> info.QuestType >> info.QuestLevel >> info.QuestScalingFactionGroup >> info.QuestMaxScalingLevel >> info.QuestPackageID >> info.QuestMinLevel >> info.QuestSortID >> info.QuestInfoID;
	packet >> info.SuggestedGroupNum >> info.RewardNextQuest >> info.RewardXPDifficulty >> info.RewardXPMultiplier;
	packet >> info.RewardMoney >> info.RewardMoneyDifficulty >> info.RewardMoneyMultiplier >> info.RewardBonusMoney;
	for (uint32 i = 0; i < QUEST_REWARD_DISPLAY_SPELL_COUNT; i++)
		packet >> info.RewardDisplaySpell[i];
	packet >> info.RewardSpell >> info.RewardHonor >> info.RewardKillHonor;
	packet >> info.RewardArtifactXPDifficulty >> info.RewardArtifactXPMultiplier >> info.RewardArtifactCategoryID;
	packet >> info.StartItem >> info.Flags >> info.FlagsEx >> info.FlagsEx2;
	for (uint32 i = 0; i < QUEST_REWARD_ITEM_COUNT; i ++)
	{
		packet >> info.RewardItems[i] >> info.RewardAmount[i] >> info.ItemDrop[i] >> info.ItemDropQuantity[i];
	}
	for (uint32 i = 0; i < QUEST_REWARD_CHOICES_COUNT; i ++)
	{
		packet >> info.UnfilteredChoiceItems[i].ItemID >>  info.UnfilteredChoiceItems[i].Quantity >> info.UnfilteredChoiceItems[i].DisplayID;
	}
	packet >> info.POIContinent;
	packet >> info.POIx >> info.POIy;
	packet >> info.POIPriority >> info.RewardTitle >> info.RewardArenaPoints >> info.RewardSkillLineID >> info.RewardNumSkillUps >> info.PortraitGiver >> info.PortraitGiverMount >> info.PortraitGiverModelSceneID >> info.PortraitTurnIn;
	for (uint32 i = 0 ; i < QUEST_REWARD_REPUTATIONS_COUNT; i ++)
	{
		packet >> info.RewardFactionID[i] >> info.RewardFactionValue[i] >> info.RewardFactionOverride[i] >> info.RewardFactionCapIn[i];
	}
	packet >> info.RewardFactionFlags;
	for (uint32 i = 0; i < QUEST_REWARD_CURRENCY_COUNT; i ++)
	{
		packet >> info.RewardCurrencyID[i] >> info.RewardCurrencyQty[i];
	}
	packet >> info.AcceptedSoundKitID >> info.CompleteSoundKitID;
	packet >> info.AreaGroupID >> info.TimeAllowed;
	uint32 objectCount, treasurePickerCount2;
	packet >> objectCount >> info.AllowableRaces >> info.TreasurePickerID;
#ifdef ERA
	packet >> treasurePickerCount2;
#endif
	packet >> info.Expansion;//
	uint32 ManagedWorldStateID, QuestSessionBonus, QuestGiverCreatureID;// , conditionalQuestDescriptionCount, conditionalQuestCompletionLogCount;
	packet >> ManagedWorldStateID >> QuestSessionBonus >> QuestGiverCreatureID;// >> conditionalQuestDescriptionCount >> conditionalQuestCompletionLogCount;


	uint32 bits26 = packet.ReadBits(9);
	uint32 bits154 = packet.ReadBits(12);
	uint32 bits904 = packet.ReadBits(12);
	uint32 bits1654 = packet.ReadBits(9);
	uint32 bits1789 = packet.ReadBits(10);
	uint32 bits2045 = packet.ReadBits(8);
	uint32 bits2109 = packet.ReadBits(10);
	uint32 bits2365 = packet.ReadBits(8);
	uint32 bits2429 = packet.ReadBits(11);
	packet.ResetBits();

	std::map<int, MyQuest>::iterator  myquest = m_game.m_questMgr.quests.find(info.QuestID);
	if (myquest != m_game.m_questMgr.quests.end())
	{
		myquest->second.objectives.clear();
		myquest->second.minlevel = info.QuestMinLevel;
		myquest->second.nextId = info.RewardNextQuest;
		myquest->second.hasInfoed = true;
		if (info.RewardNextQuest)
		{
			m_game.m_questMgr.preQuests[info.RewardNextQuest] = info.QuestID;
			m_game.m_questMgr.nextQuests[info.QuestID] = info.RewardNextQuest;
		}
	}
	for (uint32 i = 0; i < objectCount; ++i)
    {
        QuestObjective Objective;
#ifdef ERA
		uint32 type;
		packet >> Objective.ID >> type >> Objective.StorageIndex >> Objective.ObjectID >> Objective.Amount >> Objective.Flags >> Objective.Flags2 >> Objective.ProgressBarWeight;
		Objective.Type = type;
#else
		packet >> Objective.ID >> Objective.Type >> Objective.StorageIndex >> Objective.ObjectID >> Objective.Amount >> Objective.Flags >> Objective.Flags2 >> Objective.ProgressBarWeight;
#endif
		uint32 VisualEffects;
		packet >> VisualEffects;
        for (uint32 j = 0; j < VisualEffects; ++j)
        {
			uint32 effectId;
			packet >> effectId;
			Objective.VisualEffects.push_back(effectId);
        }
        uint32 length = packet.ReadBits(8);
        packet.ResetBits();
		packet.read_string(Objective.Description, length);

		info.Objectives.push_back(Objective);

		if (myquest != m_game.m_questMgr.quests.end()/* && (myquest->second.objectiveId == 0 || (myquest->second.type != QuestType::REPEATABLE_QUEST && myquest->second.objectiveId == Objective.ObjectID))*/)
			myquest->second.objectives.push_back(Objective);
    }

	packet.read_string(info.LogTitle, bits26);
	packet.read_string(info.LogDescription, bits154);
    packet.read_string(info.QuestDescription, bits904);
    packet.read_string(info.AreaDescription, bits1654);
    packet.read_string(info.PortraitGiverText, bits1789);
    packet.read_string(info.PortraitGiverName, bits2045);
    packet.read_string(info.PortraitTurnInText, bits2109);
    packet.read_string(info.PortraitTurnInName, bits2365);
    packet.read_string(info.QuestCompletionLog, bits2429);

	if (m_game.m_action.m_nMagic == questId)
		m_game.m_action.Unlock(CActionState::_QUEST_QUERY, questId);

}

ByteBuffer& operator >> (ByteBuffer& packet, QuestRewards& rewards)
{
	uint32 choiceCount;
#ifdef ERA
	for (uint32 i = 0; i < QUEST_REWARD_ITEM_COUNT; ++i)
	{
		packet >> rewards.ItemID[i] >> rewards.ItemQty[i];
	}
	for (uint32 i = 0; i < QUEST_REWARD_CURRENCY_COUNT; ++i)
	{
		uint32 BonusQty;
		packet >> rewards.CurrencyID[i] >> rewards.CurrencyQty[i] >> BonusQty;
	}

	packet >> rewards.ChoiceItemCount;
	packet >> rewards.ItemCount;

	packet >> rewards.Money >> rewards.XP >> rewards.ArtifactXP >> rewards.ArtifactCategoryID >> rewards.Honor >> rewards.Title >> rewards.FactionFlags;

	for (uint32 i = 0; i < QUEST_REWARD_REPUTATIONS_COUNT; ++i)
	{
		packet >> rewards.FactionID[i] >> rewards.FactionValue[i] >> rewards.FactionOverride[i] >> rewards.FactionCapIn[i];
	}
	for (uint32 i = 0; i < QUEST_REWARD_DISPLAY_SPELL_COUNT; ++i)
		packet >> rewards.SpellCompletionDisplayID[i];
	packet >> rewards.SpellCompletionID;
	packet >> rewards.SkillLineID >> rewards.NumSkillUps >> rewards.TreasurePickerID;

	for (uint32 i = 0; i < QUEST_REWARD_CHOICES_COUNT; ++i)
	{
		uint32 lootType = packet.ReadBits(2);
		packet.ResetBits();
		packet >> rewards.ChoiceItems[i].Item >> rewards.ChoiceItems[i].Quantity;
	}

	bool IsBoostSpell = packet.ReadBit();
	packet.ResetBits();

#else
	packet >> rewards.ChoiceItemCount;
	packet >> rewards.ItemCount;
	for (uint32 i = 0; i < QUEST_REWARD_ITEM_COUNT; ++i)
	{
		packet >> rewards.ItemID[i] >> rewards.ItemQty[i];
	}
	packet >> rewards.Money >> rewards.XP >> rewards.ArtifactXP >> rewards.ArtifactCategoryID >> rewards.Honor >> rewards.Title >> rewards.FactionFlags;

	for (uint32 i = 0; i < QUEST_REWARD_REPUTATIONS_COUNT; ++i)
	{
		packet >> rewards.FactionID[i] >> rewards.FactionValue[i] >> rewards.FactionOverride[i] >> rewards.FactionCapIn[i];
	}
	for (uint32 i = 0; i < QUEST_REWARD_DISPLAY_SPELL_COUNT; ++i)
		packet >> rewards.SpellCompletionDisplayID[i];
	packet >> rewards.SpellCompletionID;

	for (uint32 i = 0; i < QUEST_REWARD_CURRENCY_COUNT; ++i)
	{
		packet >> rewards.CurrencyID[i] >> rewards.CurrencyQty[i];
	}
	packet >> rewards.SkillLineID >> rewards.NumSkillUps >> rewards.TreasurePickerID;

	for (uint32 i = 0; i < QUEST_REWARD_CHOICES_COUNT; ++i)
	{
		uint32 lootType = packet.ReadBits(2);
		packet.ResetBits();
		packet >> rewards.ChoiceItems[i].Item >> rewards.ChoiceItems[i].Quantity;
	}

	bool IsBoostSpell = packet.ReadBit();
	packet.ResetBits();
#endif

	return packet;
}

void QuestMgr::OnQuestGiverDetail(OpcodeServer cmd, ByteBuffer& packet)
{
	QuestGiverQuestDetails detail;
	packet >> detail.QuestGiverGUID >> detail.InformUnit;
	packet >> detail.QuestID >> detail.QuestPackageID >> detail.PortraitGiver >> detail.PortraitGiverMount >> detail.PortraitGiverModelSceneID >> detail.PortraitTurnIn;
    for (int i = 0; i < 3; i++)
		packet >> detail.QuestFlags[i];
	packet >> detail.SuggestedPartyMembers;

	uint32 LearnSpellsCount, DescEmotesCount, ObjectivesCount, QuestGiverCreatureID, conditionalDescriptionTextCount;
	packet >> LearnSpellsCount >> DescEmotesCount >> ObjectivesCount;
	packet >> detail.QuestStartItemID >> detail.QuestSessionBonus >> QuestGiverCreatureID;
#ifdef ERA
	uint32 QuestInfoID;
	packet >> QuestInfoID;
#endif
	packet >> conditionalDescriptionTextCount;

    for (uint32 i = 0; i < LearnSpellsCount; i++)
	{
		int32 spell;
		packet >> spell;
		detail.LearnSpells.push_back(spell);
	}
    for (uint32 i = 0; i < DescEmotesCount; i++)
    {
		QuestDescEmote emote;
		packet >> emote.Type >> emote.Delay;
		detail.DescEmotes.push_back(emote);
	}
    for (uint32 i = 0; i < ObjectivesCount; i++)
    {
		QuestObjectiveSimple qos;
		uint32 type;
#ifdef ERA
		packet >> qos.ID >> type >> qos.ObjectID >> qos.Amount;
		qos.Type = type;
#else
		packet >> qos.ID >> qos.ObjectID >> qos.Amount >> qos.Type;
#endif
		detail.Objectives.push_back(qos);

    }


    uint32 questTitleLen = packet.ReadBits(9);
    uint32 descriptionTextLen = packet.ReadBits(12);
    uint32 logDescriptionLen = packet.ReadBits(12);
    uint32 portraitGiverTextLen = packet.ReadBits(10);
    uint32 portraitGiverNameLen = packet.ReadBits(8);
    uint32 portraitTurnInTextLen = packet.ReadBits(10);
    uint32 portraitTurnInNameLen = packet.ReadBits(8);

	detail.AutoLaunched = packet.ReadBit();
	bool Unused = packet.ReadBit();
	detail.StartCheat = packet.ReadBit();
	detail.DisplayPopup = packet.ReadBit();

    packet.ResetBits();

	packet >> detail.Rewards;

    packet.read_string(detail.QuestTitle, questTitleLen);
    packet.read_string(detail.DescriptionText, descriptionTextLen);
    packet.read_string(detail.LogDescription, logDescriptionLen);
	packet.read_string(detail.PortraitGiverText, portraitGiverTextLen);
	packet.read_string(detail.PortraitGiverName, portraitGiverNameLen);
	packet.read_string(detail.PortraitTurnInText, portraitTurnInTextLen);
    packet.read_string(detail.PortraitTurnInName, portraitTurnInNameLen);

	if (m_game.m_action.m_type == CActionState::_QUEST_SESSION)
	{
		TCHAR strDisplayName[128];
#ifdef UNICODE
		ASSERT(MultiByteToWideChar(CP_UTF8, 0, detail.QuestTitle.c_str(), -1, strDisplayName, sizeof(strDisplayName)) != 0);
#else
		strcpy(strDisplayName, detail.QuestTitle.c_str());
#endif
		std::map<int, MyQuest>::iterator i = m_game.m_questMgr.quests.find(detail.QuestID);
		if (i != m_game.m_questMgr.quests.end())
		{
			if (i->second.type != QuestType::REPEATABLE_QUEST || !m_game.m_questMgr.IsTaskDone(i->second))
			{
				m_game.Log(2, _T("Accept quest %d %s"), detail.QuestID, strDisplayName);
				AcceptQuest(detail.QuestGiverGUID, detail.QuestID);
			}
		}
	}
}

struct GossipQuestText
{
	uint32 questid, ContentTuningID, questicon, questlevel, QuestMaxScalingLevel, flags1, flags2;
	string title;
};

void ReadGossipQuestTextData(ByteBuffer& packet, GossipQuestText &quest)
{
	packet >> quest.questid >> quest.ContentTuningID >> quest.questicon >> quest.questlevel >> quest.QuestMaxScalingLevel;
#ifdef ERA
	uint32 Unused1102;
	packet >> Unused1102;
#endif
	packet >> quest.flags1 >> quest.flags2;
#ifdef ERA
	uint32 flag3;
	packet >> flag3;
#endif

	bool repeatable = packet.ReadBit();
#ifdef ERA
	bool ResetByScheduler = packet.ReadBit();
#endif
	//3.4.3
	bool Important = packet.ReadBit();
#ifdef ERA
	bool Meta = packet.ReadBit();
#endif

	uint32 title_len = packet.ReadBits(9);
	packet.ResetBits();
	packet.read_string(quest.title, title_len);

}

void QuestMgr::OnGossipQuest(WoWGUID & npc, uint32 questcount, ByteBuffer& packet)
{
	uint32 complete = 0;
	uint32 notstart = 0;
	for (uint32 i = 0; i < questcount; i++)
	{
		GossipQuestText quest;
		ReadGossipQuestTextData(packet, quest);

		if (complete)
			continue;
		QuestStatus status = m_game.m_questMgr.GetQuestStatus(quest.questid);
		if (status == QuestStatus::COMPLETE)
		{
			complete = quest.questid;
			continue;
		}
		if (notstart)
			continue;
		if (status == QuestStatus::NOT_START)
			notstart = quest.questid;
	}

	if (m_game.m_action.m_type != CActionState::_QUEST_SESSION)
		return;
	if (complete)
		CompleteQuest(npc, complete);
	else if (notstart)
	{
		ByteBuffer data;
		data << npc;
		data << notstart;
		data.WriteBit(1);
		data.FlushBits();
		m_game.SendPacket(CMSG_QUEST_GIVER_QUERY_QUEST, data);
	}
	else
		m_game.m_action.Unlock(CActionState::_QUEST_SESSION);
}

void QuestMgr::OnQuestGiverStatus(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID giverId;
	uint32 status;
	packet >> giverId >> status;
}

void QuestMgr::OnQuestGiverStatusMultiple(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 count;
	packet >> count;
	for (uint32 i = 0; i < count; ++i)
    {
		WoWGUID giverId;
		uint32 status;
		packet >> giverId >> status;
    }
}

void QuestMgr::OnQuestCompletionNpcResponse(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 count;
	packet >> count;
    // QuestCompletionNPC
    for (uint32 i = 0; i < count; ++i)
    {
		uint32 questId, npcCount;
		packet >> questId >> npcCount;
        for (uint32 j = 0; j < npcCount; ++j)
		{
			uint32 npc;
			packet >> npc;
		}
    }
}

void QuestMgr::OnQuestGiverQuestComplete(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 QuestId, SkillLineIDReward, MoneyReward, NumSkillUpsReward, XpReward;
	packet >> QuestId >> XpReward >> MoneyReward >> SkillLineIDReward  >> NumSkillUpsReward;
	bool UseQuestReward = packet.ReadBit();
	bool LaunchGossip = packet.ReadBit();
	bool LaunchQuest = packet.ReadBit();
	bool HideChatMessage = packet.ReadBit();

	ItemInstance item;
	packet >> item;

	if (m_game.m_questMgr.nextQuests.find(QuestId) == m_game.m_questMgr.nextQuests.end()//if has next quest, will accept that quest and unlock
		&& !DBStore::g_instance.m_QuestV2Store.HasRecord(QuestId))
		m_game.m_action.Unlock(CActionState::_QUEST_SESSION);
}

void QuestMgr::OnQuestGiverOfferReward(OpcodeServer cmd, ByteBuffer& packet)
{
	QuestGiverQuestDetails detail;
	uint32 QuestGiverCreatureID, EmotesCount;
#ifdef ERA
	packet >> detail.Rewards;
	packet >> EmotesCount;
	packet >> detail.QuestGiverGUID;
	for (uint32 i = 0; i < 3; i++)
		packet >> detail.QuestFlags[i];
	packet >> QuestGiverCreatureID >> detail.QuestID;
	packet >> detail.SuggestedPartyMembers;
	uint32 QuestInfoID;
	packet >> QuestInfoID;
#else
	packet >> detail.QuestGiverGUID;
	packet >> QuestGiverCreatureID >> detail.QuestID;
	for (uint32 i = 0; i < 3; i++)
		packet >> detail.QuestFlags[i];
	packet >> detail.SuggestedPartyMembers;
	packet >> EmotesCount;
#endif
	for (uint32 i = 0; i < EmotesCount; i++)
	{
		detail.DescEmotes.push_back(QuestDescEmote());
		packet >> detail.DescEmotes[i].Type >> detail.DescEmotes[i].Delay;
	}
	detail.AutoLaunched = packet.ReadBit();
	packet.ResetBits();
#ifndef ERA
	packet >> detail.Rewards;
#endif
	uint32 QuestGiverCreatureID_again, conditionalRewardTextCount;
	packet >> detail.QuestPackageID >> detail.PortraitGiver >> detail.PortraitGiverMount >> detail.PortraitGiverModelSceneID >> detail.PortraitTurnIn >> QuestGiverCreatureID_again;
	packet >> conditionalRewardTextCount;
#ifdef ERA
	uint32 questTitleLen = packet.ReadBits(9);
	uint32 rewardTextLen = packet.ReadBits(12);
	uint32 portraitGiverTextLen = packet.ReadBits(10);
	uint32 portraitGiverNameLen = packet.ReadBits(8);
	uint32 portraitTurnInTextLen = packet.ReadBits(10);
	uint32 portraitTurnInNameLen = packet.ReadBits(8);
	packet.ResetBits();
	for (int i = 0; i < conditionalRewardTextCount; i++)
	{
		uint32 PlayerConditionID, QuestGiverCreatureID;
		packet >> PlayerConditionID >> QuestGiverCreatureID;
		uint32 len = packet.ReadBits(12);
		packet.ResetBits();
		std::string Text;
		packet.read_string(Text, len);
	}
#else
	for (int i = 0; i < conditionalRewardTextCount; i++)
	{
		uint32 PlayerConditionID, QuestGiverCreatureID;
		packet >> PlayerConditionID >> QuestGiverCreatureID;
		uint32 len = packet.ReadBits(12);
		packet.ResetBits();
		std::string Text;
		packet.read_string(Text, len);
	}

	uint32 questTitleLen = packet.ReadBits(9);
	uint32 rewardTextLen = packet.ReadBits(12);
	uint32 portraitGiverTextLen = packet.ReadBits(10);
	uint32 portraitGiverNameLen = packet.ReadBits(8);
	uint32 portraitTurnInTextLen = packet.ReadBits(10);
	uint32 portraitTurnInNameLen = packet.ReadBits(8);
	packet.ResetBits();
#endif

	std::string RewardText;
    packet.read_string(detail.QuestTitle, questTitleLen);
    packet.read_string(RewardText, rewardTextLen);
	packet.read_string(detail.PortraitGiverText, portraitGiverTextLen);
	packet.read_string(detail.PortraitGiverName, portraitGiverNameLen);
	packet.read_string(detail.PortraitTurnInText, portraitTurnInTextLen);
    packet.read_string(detail.PortraitTurnInName, portraitTurnInNameLen);


	if (m_game.m_action.m_type != CActionState::_QUEST_SESSION)
		return;

	TCHAR strDisplayName[128];
#ifdef UNICODE
		ASSERT(MultiByteToWideChar(CP_UTF8, 0, detail.QuestTitle.c_str(), -1, strDisplayName, sizeof(strDisplayName)) != 0);
#else
		strcpy(strDisplayName, detail.QuestTitle.c_str());
#endif
	m_game.Log(2, _T("Complete quest %d %s"), detail.QuestID, strDisplayName);

	if (detail.Rewards.ChoiceItemCount > 0)
	{
		if (detail.Rewards.ChoiceItemCount == 1)
			ChooseReward(detail.QuestGiverGUID, detail.QuestID, detail.Rewards.ChoiceItems[0].Item.ItemID);
		else
		{
			int best = 0;
			int bestIndex = -1;
			uint32 level = m_game.m_player.GetLevel();
			uint32 klass = m_game.m_player.GetClass();
			uint32 spec = m_game.m_player.GetCurrentSpec();
			uint8 dmgScale = m_game.GetItemDamageScale();
			uint8* modScale = m_game.GetItemModScale();
			int gold = 0;
			int goldIndex = -1;

			for (int i = 0; i < detail.Rewards.ChoiceItemCount; i++)
			{
				int score = m_game.m_player.m_itemmanager.IsBetter(level, klass, spec, dmgScale, modScale, detail.Rewards.ChoiceItems[i].Item);
				if (score > best)
				{
					best = score;
					bestIndex = i;
				}
				ItemProto* proto = m_game.m_player.m_itemmanager.GetItemProto(detail.Rewards.ChoiceItems[i].Item.ItemID);
				if (proto && proto->SellPrice > gold)
				{
					gold = proto->SellPrice;
					goldIndex = i;
				}
			}
			if (best > 0)
				ChooseReward(detail.QuestGiverGUID, detail.QuestID, detail.Rewards.ChoiceItems[bestIndex].Item.ItemID);
			else if (gold > 0)
				ChooseReward(detail.QuestGiverGUID, detail.QuestID, detail.Rewards.ChoiceItems[goldIndex].Item.ItemID);
			else
				ChooseReward(detail.QuestGiverGUID, detail.QuestID, detail.Rewards.ChoiceItems[0].Item.ItemID);
		}
	}
	else
		ChooseReward(detail.QuestGiverGUID, detail.QuestID, 0);
}
void QuestMgr::OnQuestGiverQuestFailed(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 QuestID, reason;
	packet >> QuestID >> reason;
	if (m_game.m_action.m_type == CActionState::_QUEST_SESSION)
		m_game.m_action.Unlock(CActionState::_QUEST_SESSION, reason);
	else if (m_game.m_action.m_type == CActionState::_QUEST_ACCEPT)
	{
		if (reason == EQUIP_ERR_INV_FULL)
		{
			if (m_game.m_player.m_itemmanager.MakeSpace())
			{
				AcceptQuest(m_game.m_action.m_nMagicGuid, QuestID);
				return;
			}
		}
		m_game.m_action.Unlock(CActionState::_QUEST_ACCEPT, reason);
	}
}

//when will this packet send to us
void QuestMgr::OnQuestUpdateAddCredit(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID VictimGUID;
	packet >> VictimGUID;
	uint32 QuestID, ObjectID;
	uint16 Count, Required;
	uint8 ObjectiveType;
	packet >> QuestID >> ObjectID >> Count >> Required >> ObjectiveType;

	if (Required > 0 && Count == Required)
	{
		m_game.m_questMgr.lastObjectiveCompleteTicks = GetTickCount64();
		m_game.m_action.Unlock(CActionState::_RUN, SMSG_QUEST_UPDATE_ADD_CREDIT);
	}
}
//from object update
void MyQuestMgr::OnQuestUpdate(uint32 questId, uint32 counterIndex, uint16 newValue)
{
	for (std::map<int, MyQuest>::iterator i = quests.begin(); i != quests.end(); i++)
	{
		if (i->second.questId != questId)
			continue;
		for (list<QuestObjective>::iterator j = i->second.objectives.begin(); j != i->second.objectives.end(); j++)
		{
			if (j->StorageIndex != counterIndex)
				continue;
			if (j->ObjectID != currentObjectId)
			{
				m_game.Log(2, _T("Quest %d Updating is not same as current objective: %d¡£"), questId, j->ObjectID, currentObjectId);
				break;
			}
			if (j->Amount == newValue)
			{
				m_game.m_questMgr.lastObjectiveCompleteTicks = GetTickCount64();
				m_game.Log(2, _T("Last Quest %d objective %d completed, update last tick: %x¡£"), questId, j->ObjectID, m_game.m_questMgr.lastObjectiveCompleteTicks);
				m_game.m_action.Unlock(CActionState::_RUN, SMSG_QUEST_UPDATE_ADD_CREDIT);
			}
			break;
		}
		break;
	}
}

void QuestMgr::OnClearQuestCompletedBits(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 count;
	packet >> count;
    for (uint32 i = 0; i < count; i++)
	{
		uint32 Qbits;
		packet >> Qbits;
	}
}


void QuestMgr::OnQuestGiverQuestList(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 complete = 0;
	uint32 notstart = 0;

	WoWGUID QuestGiverGUID;
	packet >> QuestGiverGUID;
	uint32 GreetEmoteDelay, GreetEmoteType;
	packet >> GreetEmoteDelay >>  GreetEmoteType;
	uint32 GossipTextCount;
	packet >> GossipTextCount;
	uint32 bits16 = packet.ReadBits(11);
	packet.ResetBits();

    for (uint32 i = 0; i < GossipTextCount; i++)
	{
		GossipQuestText quest;
		ReadGossipQuestTextData(packet, quest);


		if (complete)
			continue;
		QuestStatus status = m_game.m_questMgr.GetQuestStatus(quest.questid);
		if (status == QuestStatus::COMPLETE)
		{
			complete = quest.questid;
			continue;
		}
		if (notstart)
			continue;
		if (status == QuestStatus::NOT_START)
		{
			notstart = quest.questid;
		}
	}
	std::string Greeting;
	packet.read_string(Greeting, bits16);

	if (m_game.m_action.m_type != CActionState::_QUEST_SESSION)
		return;
	if (complete)
	{
		CompleteQuest(QuestGiverGUID, complete);
	}
	else if (notstart)
	{
		ByteBuffer data;
		data << QuestGiverGUID;
		data << notstart;
		data.WriteBit(1);
		data.FlushBits();
		m_game.SendPacket(CMSG_QUEST_GIVER_QUERY_QUEST, data);
	}
	else
		m_game.m_action.Unlock(CActionState::_QUEST_SESSION);
}

void QuestMgr::OnQuestGiverRequestItems(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 QuestObjectiveCollectCount, QuestCurrencyCount, flags[3], StatusFlags, QuestInfoID;
	uint32 QuestGiverCreatureID, QuestID, CompEmoteDelay, CompEmoteType, SuggestPartyMembers, MoneyToGet;
	WoWGUID QuestGiverGUID;

#ifdef ERA
	packet >> QuestObjectiveCollectCount >> QuestCurrencyCount;
	packet >> QuestGiverGUID;
	for (int i = 0; i < 3; i++)
		packet >> flags[i];
	packet >> StatusFlags;
	packet >> QuestGiverCreatureID >> QuestID >> CompEmoteDelay >> CompEmoteType;
	packet >> SuggestPartyMembers >> MoneyToGet >> QuestInfoID;
	for (uint32 i = 0; i < QuestObjectiveCollectCount; i++)
	{
		uint32 ObjectID, Amount, Flags;
		packet >> ObjectID >> Amount >> Flags;
	}
	for (uint32 i = 0; i < QuestCurrencyCount; i++)
	{
		uint32 CurrencyID, Amount;
		packet >> CurrencyID >> Amount;
	}
	bool AutoLaunched = packet.ReadBit();
	bool ResetByScheduler = packet.ReadBit();
	packet.ResetBits();
	//uint32 QuestGiverCreatureID;
	uint32 conditionalCompletionTextCount;
	packet >> QuestGiverCreatureID;//again
	packet >> conditionalCompletionTextCount;
#else
	packet >> QuestGiverGUID;
	packet >> QuestGiverCreatureID >> QuestID >> CompEmoteDelay >> CompEmoteType;

    for (int i = 0; i < 2; i++)
		packet >> flags[i];
	packet >> SuggestPartyMembers >> MoneyToGet >> QuestObjectiveCollectCount >> QuestCurrencyCount >> StatusFlags;

    for (uint32 i = 0; i < QuestObjectiveCollectCount; i++)
    {
		uint32 ObjectID, Amount, Flags;
		packet >> ObjectID >> Amount >> Flags;
    }

    for (uint32 i = 0; i < QuestCurrencyCount; i++)
    {
		uint32 CurrencyID, Amount;
		packet >> CurrencyID >> Amount;
    }

    bool AutoLaunched = packet.ReadBit();
    packet.ResetBits();
#endif
    uint32 bits3016 = packet.ReadBits(9);
    uint32 bits16 = packet.ReadBits(12);
    packet.ResetBits();
	std::string QuestTitle, CompletionText;
	packet.read_string(QuestTitle, bits3016);
	packet.read_string(CompletionText, bits16);

	if (!DBStore::g_instance.m_QuestV2Store.HasRecord(QuestID) || m_game.m_questMgr.GetQuestStatus(QuestID) == QuestStatus::COMPLETE)
		RequestReward(QuestGiverGUID, QuestID);
	else
		m_game.m_action.Unlock(CActionState::_QUEST_SESSION);
}

void QuestMgr::OnQuestUpdateComplete(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 QuestID;
	packet >> QuestID;
	{
		m_game.m_questMgr.lastObjectiveCompleteTicks = GetTickCount64();
		m_game.m_action.Unlock(CActionState::_RUN, SMSG_QUEST_UPDATE_ADD_CREDIT);
	}

}

void QuestMgr::OnQuestUpdateAddCreditSimple(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 QuestID, ObjectID;
	uint8 ObjectiveType;
	packet >> QuestID >> ObjectID >> ObjectiveType;
}

void QuestMgr::OnQuestPushResult(OpcodeServer cmd, ByteBuffer& packet)
{
	WoWGUID SenderGUID;
	uint8 Result;
	packet >> SenderGUID >> Result;
}
void QuestMgr::OnSetQuestCompletedBit(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 Bit, QuestID;
	packet >> Bit >> QuestID;
}

void QuestMgr::OnQuestGiverInvalidQuest(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 reason, ContributionRewardID;
	packet >> reason >> ContributionRewardID;
	bool SendErrorMessage = packet.ReadBit();
    uint32 len = packet.ReadBits(9);
	packet.ResetBits();
	std::string ReasonText;
	packet.read_string(ReasonText, len);

	m_game.m_action.Unlock(CActionState::_QUEST_SESSION);
}

void QuestMgr::OnDailyQuestReset(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 count;
	packet >> count;
}

void QuestMgr::OnQuestConfirmAccept(OpcodeServer cmd, ByteBuffer& packet)
{
	uint32 QuestID;
	WoWGUID InitiatedBy;
	packet >> QuestID >> InitiatedBy;
    uint32 len = packet.ReadBits(10);
	packet.ResetBits();
	std::string QuestTitle;
	packet.read_string(QuestTitle, len);
}
/////////////////////////////////////////////////////////////////////
//
/////////////////////////////////////////////////////////////////////
MyQuestMgr::MyQuestMgr(CGame& game) : m_game(game), currentObjectId(0)
{

}
void MyQuestMgr::QueryAllExistQuests()
{
	int questId = 0;
	for (int i = 0; i < MAX_QUEST_COUNTS; i ++)
	{
		questId = m_game.m_player.m_player->m_playerData.QuestLog[i].QuestID;
		if (questId)
		{
			AddQuest(questId, -1, QuestType::NONE);
			quests[questId].log = &m_game.m_player.m_player->m_playerData.QuestLog[i];
			m_game.m_quest.QueryQuestNoWait(questId);
		}
	}
	uint64 now = GetTickCount64();
	do {
		std::map<int, MyQuest>::iterator i = quests.begin();
		for (; i != quests.end(); i++)
		{
			if (!i->second.hasInfoed)
				break;
		}
		if (i == quests.end())
			break;
		Sleep(100);
	} while (GetTickCount64() - now < 5000);
}

bool MyQuestMgr::AddQuest(int id, int prev, QuestType type, QuestAction action, uint32 level, uint32 objective, uint32 extraValue, uint32 extraValue2, IQuestCallback *callback)
{
	if (type == QuestType::NORMAL || type == QuestType::PARTIAL || type == QuestType::FOLLOW || type == QuestType::ESCORT || type == QuestType::REPEATABLE_QUEST)
	{
		if (id > 0 && IsQuestDone(id))
		{
			m_game.Log(2, _T("Quest %d have done!"), id);
			return false;
		}
	}
	if (type == QuestType::MONSTER_LEVEL)
	{
		if (m_game.GetLevel() >= level)
			return false;
	}
	//if (id && quests.find(id) != quests.end())
	//	m_game.Log(1, _T("Quest %d already in my list!"), id);
	if (type == QuestType::NORMAL || type == QuestType::PARTIAL || type == QuestType::FOLLOW || type == QuestType::ESCORT || type == QuestType::REPEATABLE_QUEST)
	{
		if (level && m_game.GetLevel() < level)
		{
			m_game.Log(1, _T("Not hit the required level:%d!"), level);
			return false;
		}
	}

	MyQuest& quest = quests[id];
	quest.questId = id;
	quest.prev = prev;
	quest.type = type;
	quest.action = action;
	quest.objectiveId = objective;
	quest.nextId = 0;
	quest.level = level;
	if (quest.type == QuestType::NORMAL || quest.type == QuestType::PARTIAL || quest.type == QuestType::FOLLOW || type == QuestType::ESCORT || type == QuestType::REPEATABLE_QUEST)
	{
		if (level)
			quest.minlevel = level;
	}
	quest.extraValue = extraValue;
	quest.extraValue2 = extraValue2;
	quest.callback = callback;
	quest.log = NULL;
	//i need the objective info
	//quest.hasInfoed = false;
	//quest.log = NULL;
	if (quest.type == QuestType::NORMAL || quest.type == QuestType::PARTIAL || quest.type == QuestType::FOLLOW || type == QuestType::ESCORT || type == QuestType::REPEATABLE_QUEST)
	{
		if (quest.questId > 0)
		{
			for (uint16 i = 0; i < MAX_QUEST_LOG_SIZE; ++i)
				if (GetQuestSlotQuestId(i) == id)
				{
					uint32 state = m_game.m_player.m_player->m_playerData.QuestLog[i].StateFlags._value;
					if (!(state & QuestSlotStateMask::QUEST_STATE_FAIL) && action == QuestAction::ACCEPT)
					{
						m_game.Log(2, _T("already on this quest %d!"), id);
						//quests.erase(id);
						quest.type = QuestType::NONE;
						return false;
					}
					quest.log = &m_game.m_player.m_player->m_playerData.QuestLog[i];
					break;
				}
		}
	}
	if (quest.type != QuestType::NORMAL && quest.type != QuestType::PARTIAL && quest.type != QuestType::FOLLOW && quest.type != QuestType::ESCORT && quest.type != QuestType::REPEATABLE_QUEST)
		return  true;
	if (quest.questId > 0 && (action & (QuestAction::START | QuestAction::TURNIN)) && (action & QuestAction::ACCEPT) == 0 && quest.log == NULL)
	{
		m_game.Log(2, _T("Impossible to finish this quest %d in this run"), id);
		quests.erase(id);
		return false;
	}
	if (quest.questId > 0 && (action & QuestAction::TURNIN) && (action & QuestAction::START) == 0 && quest.log != NULL)
	{
		if (!quest.hasInfoed)
			m_game.m_quest.QueryQuest(0, quest.questId);
		if (!quest.IsComplete(&m_game))
		{
			m_game.Log(2, _T("Impossible to turnin this quest %d in this run"), id);
			//quests.erase(id);
			return false;
		}
	}
	m_game.Log(2, _T("Add quest %d successfully"), id);
	return true;
}

void MyQuestMgr::RemoveFailedQuests()
{
	uint16 j = 0;
	for (; j < MAX_QUEST_LOG_SIZE; ++j)
	{
		int questId = 0;
		if (questId = GetQuestSlotQuestId(j))
		{
			uint32 state = m_game.m_player.m_player->m_playerData.QuestLog[j].StateFlags._value;
			if (state & QuestSlotStateMask::QUEST_STATE_FAIL)
			{
				if (m_game.m_quest.AbandonQuest(j, questId))
				{
					std::map<int, MyQuest>::iterator i = quests.find(questId);
					if (i != quests.end())
					{
						i->second.log = NULL;
						//i->second.action = (QuestAction)((int)i->second.action | (int)QuestAction::ACCEPT);
						//only if config set accept
					}
				}

			}
		}
	}
}

uint16 GetCounter(UF::QuestLog* log, int16 index)
{
	return log == NULL ? 0 : log->ObjectiveProgress[index];
}

bool IsStoringFlag(uint8 Type)
{
	switch (Type)
	{
	case QUEST_OBJECTIVE_AREATRIGGER:
	case QUEST_OBJECTIVE_WINPETBATTLEAGAINSTNPC:
	case QUEST_OBJECTIVE_DEFEATBATTLEPET:
	//case QUEST_OBJECTIVE_CRITERIA_TREE:
		return true;
	default:
		break;
	}
	return false;
}
bool IsObjectiveComplete(CGame *game, UF::QuestLog* log, QuestObjective* objective)
{
	if (IsStoringFlag(objective->Type))
		return log->StateFlags & (256 << objective->StorageIndex);
	return objective->Amount ? (GetCounter(log, objective->StorageIndex) >= objective->Amount 
		|| (objective->Type == 1 && game->m_player.m_itemmanager.GetItemCount(objective->ObjectID) >= objective->Amount)) : true;
}
bool MyQuest::IsComplete(CGame* game)
{
	if (type == QuestType::MONSTER_LEVEL)
		return game->GetLevel() >= level;
	if (log == NULL)
		return false;
	if (!hasInfoed)
		return false;

	for (list<QuestObjective>::iterator i = objectives.begin(); i != objectives.end(); i++)
	{
		if (!IsObjectiveComplete(game, log, &(*i)))
			return false;
	}
	return true;
}
bool MyQuestMgr::IsQuestItem(uint32 item)
{
	for (std::map<int, MyQuest>::iterator i = quests.begin(); i != quests.end(); i++)
	{
		if (i->second.type == QuestType::BUY_ITEM && item == i->second.extraValue)
			return true;
		if ((i->second.type == QuestType::FARM_ITEM || i->second.type == QuestType::AUCTION_ITEM) && item == i->second.objectiveId)
			return true;
		for (list<QuestObjective>::iterator j = i->second.objectives.begin(); j != i->second.objectives.end(); j++)
		{
			if (j->Type == QUEST_OBJECTIVE_ITEM && j->ObjectID == item )
				return true;
		}
	}
	return false;
}
uint32 MyQuestMgr::IsQuestNeeded(uint32 item)
{
	for (std::map<int, MyQuest>::iterator i = quests.begin(); i != quests.end(); i++)
	{
		if ((i->second.type == QuestType::FARM_ITEM || i->second.type == QuestType::AUCTION_ITEM) && item == i->second.objectiveId)
		{
			int count = m_game.m_player.m_itemmanager.GetItemCount(i->second.objectiveId);
			return  i->second.extraValue > count ? i->second.extraValue - count : 0;
		}
		if (i->second.type == QuestType::BUY_ITEM && item == i->second.extraValue)
		{
			int count = m_game.m_player.m_itemmanager.GetItemCount(i->second.extraValue);
			return  i->second.extraValue2 > count ? i->second.extraValue2 - count : 0;
		}

		for (list<QuestObjective>::iterator j = i->second.objectives.begin(); j != i->second.objectives.end(); j++)
		{
			if (j->Type == QUEST_OBJECTIVE_ITEM && j->ObjectID == item && j->Amount)
			{
				uint32 count = GetCounter(i->second.log, j->StorageIndex);
				if (count < j->Amount)
					return j->Amount - count;
				return 0;
			}
		}
	}
	return 0;
}
QuestInfo* MyQuestMgr::IsPrevQuestDone(MyQuest& quest)
{
	uint32 prev = quest.prev > 0 ? quest.prev : 0;
	if (quest.prev == -1)
	{
		std::map<uint32, uint32>::iterator preQuest = preQuests.find(quest.questId);
		if (preQuest != preQuests.end())
			prev = preQuest->second;
	}
	if (prev && !IsQuestDone(prev))
		return NULL;
	QuestInfo& questinfo = QuestDataStore::instance.quests[quest.questId];
	if (quest.prev == -1 && questinfo.prev && questinfo.prev != prev && !IsQuestDone(questinfo.prev))
	{
		ASSERT(prev == 0);//otherwise some config errors?
		m_game.Log(2, _T("Can't accept this quest :%d, because the prev is not complete, or modify the json file add Prev:0"), quest.questId);
		return NULL;
	}
	return &questinfo;
}

bool MyQuestMgr::IsTargetAllAtDangerZone(QuestExtraInfo* target)
{
	std::list<TargetInfo*> lstTarget;
	if (target->objectiveType == QUEST_OBJECTIVE_MONSTER)
		lstTarget.push_back(&QuestDataStore::instance.creatures[target->objectId]);
	else if (target->objectiveType == QUEST_OBJECTIVE_ITEM)
	{
		std::set<TargetInfo*>* infoes = &QuestDataStore::instance.items[target->objectId];
		for (std::set<TargetInfo*>::iterator k = infoes->begin(); k != infoes->end(); k++)
			lstTarget.push_back(*k);
	}
	else if (target->objectiveType == QUEST_OBJECTIVE_GAMEOBJECT)
		lstTarget.push_back(&QuestDataStore::instance.gameObjects[target->objectId]);
	else if (target->objectiveType == QUEST_OBJECTIVE_AREATRIGGER)
		lstTarget.push_back(&QuestDataStore::instance.areaTriggers[target->objectId]);
	if (lstTarget.size() == 0)
		return true;//no target info, player must face the dangerous area
	uint32 last = GetTickCount() - WILL_PASS_POS_TICKS;
	for (TargetInfo* info : lstTarget)
	{
		for (TargetPos pos : info->pos)
		{
			DangerZoneInfo* zone = NULL;
			if (!dangerousZone.find(pos.ToGrid(), &zone))
				return false;
			if (zone->lastUpdate < last)
				return false;
		}
	}
	return true;
}
TargetPos* MyQuestMgr::GetClosestPos(std::map<TargetInfo*, QuestExtraInfo>& targets, QuestExtraInfo** questInfo)
{
	std::map<uint64, TargetInfo*> targetInfoes;
	std::map<uint64, TargetPos*> targetPoses;
	uint32 mapid = m_game.GetMapID();
	for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = targets.begin(); i != targets.end(); i++)
	{
		i->second.targetCount = i->first->pos.size();
		if (i->first->type == 1 && m_uniqueCreatures.find(i->first->entry) != m_uniqueCreatures.end())
			i->second.targetCount = 1;
		for (std::vector< TargetPos>::iterator j = i->first->pos.begin(); j != i->first->pos.end(); j++)
		{
			if (j->map != mapid)
				continue;
			if (j->error)
			{
				//m_game.Log(2, _T("GetClosestPos Pos error, pass it!"));
				continue;
			}
			uint64 grid = j->ToGrid();
			targetInfoes[grid] = i->first;
			targetPoses[grid] = &(*j);
		}
	}
	//all target at error pos
	if (targetPoses.size() == 0)
	{
		for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = targets.begin(); i != targets.end(); i++)
		{
			for (std::vector< TargetPos>::iterator j = i->first->pos.begin(); j != i->first->pos.end(); j++)
			{
				if (j->map != mapid)
					continue;
				uint64 grid = j->ToGrid();
				targetInfoes[grid] = i->first;
				targetPoses[grid] = &(*j);
			}
		}
	}
	
	uint32 now = GetTickCount();
	TargetPos tpos;
	m_game.GetPosition(&tpos.x, &tpos.y, &tpos.z, NULL, NULL);
	uint64 currentRef = tpos.ToGrid();
	uint32 minD = -1;
	TargetPos* result = NULL;
	std::map<uint64, TargetInfo*>::iterator best = targetInfoes.end();
	for (std::map<uint64, TargetInfo*>::iterator i = targetInfoes.begin(); i != targetInfoes.end(); i++)
	{
		uint32* visitedTick = 0;
		if (lastVisitedPos.find(i->first, &visitedTick) && (now - *visitedTick) < WILL_PASS_POS_TICKS)//5 minutes
			continue;
		DangerZoneInfo* zone = NULL;
		if (/*i->second->pos.size() > 1 && */destDangerousZone.find(i->first, &zone) && (now - zone->lastUpdate) < DANGEROUS_POS_TICKS)
			continue;
		uint32 d = TargetPos::Distance(currentRef, i->first);
		if (d < minD)
		{
			minD = d;
			best = i;
			result = targetPoses[i->first];
			//action = targets[i->second].action;
			//objectiveType = targets[i->second].objectiveType;
			if (questInfo)
				*questInfo = &targets[i->second];
		}
	}
	if (result)
		return result;
	for (std::map<uint64, TargetInfo*>::iterator i = targetInfoes.begin(); i != targetInfoes.end(); i++)
	{
		uint32* visitedTick = 0;
		if (lastVisitedPos.find(i->first, &visitedTick) && (now - *visitedTick) < WILL_PASS_POS_TICKS)//5 minutes
			continue;
		uint32 d = TargetPos::Distance(currentRef, i->first);
		if (d < minD)
		{
			minD = d;
			best = i;
			result = targetPoses[i->first];
			//action = targets[i->second].action;
			//objectiveType = targets[i->second].objectiveType;
			if (questInfo)
			{
				*questInfo = &targets[i->second];
				(*questInfo)->atDanger = 1;
			}
		}
	}
	if (result)//this is dangerous result
		return result;
	for (std::map<uint64, TargetInfo*>::iterator i = targetInfoes.begin(); i != targetInfoes.end(); i++)
	{
		uint32 d = TargetPos::Distance(currentRef, i->first);
		if (d < minD)
		{
			minD = d;
			best = i;
			result = targetPoses[i->first];
			//action = targets[i->second].action;
			//objectiveType = targets[i->second].objectiveType;
			if (questInfo)
			{
				*questInfo = &targets[i->second];
				(*questInfo)->atDanger = 1;
			}
		}
	}
	return result;
}

bool MyQuestMgr::AllCurrentObjectiveDone(uint8 action, bool includeFollow)
{
	for (std::map<int, MyQuest>::iterator i = quests.begin(); i != quests.end(); i++)
	{
		if (i->second.type == QuestType::NONE)
			continue;
		if (IsTaskDone(i->second))
			continue;
		if (i->second.type != QuestType::FOLLOW && i->second.type != QuestType::NORMAL && i->second.type != QuestType::PARTIAL && i->second.type != QuestType::ESCORT && i->second.type != QuestType::REPEATABLE_QUEST)
			return false;

		if (i->second.type == QuestType::FOLLOW && !includeFollow)
			continue;

		if (!(i->second.action & action))
			continue;
		if ((action & QuestAction::ACCEPT) && (i->second.action & QuestAction::ACCEPT) && i->second.log == NULL)
		{
			QuestInfo* questInfo = IsPrevQuestDone(i->second);
			if (questInfo)
			{
				if (questInfo->source->type == 3)
				{
					//item trigger 
					uint8 bag, slot;
					WoWGUID item = m_game.m_player.m_itemmanager.GetItemFromInventory(questInfo->source->entry, bag, slot);
					if (!item.IsEmpty())
						return false;
				}
				else
					return false;
			}
		}
		if ((action & QuestAction::TURNIN) && (i->second.action & QuestAction::TURNIN) && i->second.IsComplete(&m_game))
			return false;

		if ((action & QuestAction::START) && (i->second.action & QuestAction::START))
		{
			if (i->second.log == NULL)//quest is not started, we will return to camp, and accpet them again
				continue;
			if (!i->second.hasInfoed)
				return false;
			for (list<QuestObjective>::iterator j = i->second.objectives.begin(); j != i->second.objectives.end(); j++)
			{
				if (!IsObjectiveComplete(&m_game, i->second.log, &(*j)))
					return false;
			}
		}
	}
	return true;
}

QuestExtraInfo* GetCreatureExtraInfo(uint32 entry, std::map<TargetInfo*, QuestExtraInfo>& targets, std::map<TargetInfo*, QuestExtraInfo>& followTargets)
{
	for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = targets.begin(); i != targets.end(); i++)
	{
		if (i->first->type == 1 && i->first->entry == entry)
			return &i->second;
	}
	for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = followTargets.begin(); i != followTargets.end(); i++)
	{
		if (i->first->type == 1 && i->first->entry == entry)
			return &i->second;
	}
	return NULL;
}
bool AroundDest(TargetPos* dest, const WorldPosition& pos)
{
	return fabs(dest->x - pos.x) < 20.f && fabs(dest->y - pos.y) < 20.f && fabs(dest->z - pos.z) < 20.f;
}

bool MyQuestMgr::Callback(IGamePlay* pGame, const WoWGUID& monster, bool loot)
{
	if (loot)
		return FALSE;
	map<WoWGUID, uint64>::iterator i = m_excludes.find(monster);
	if (i != m_excludes.end() && GetTickCount64() < (i->second + WILL_PASS_POS_TICKS))
		return TRUE;

	/*if (!monster.IsCreature() || m_game.m_object.GetUnitTarget(monster).IsEmpty())
	{
		WoWPoint objpos;
		if (!(m_game.GetObjectPosition(monster, objpos)))
		{
			m_game.Log(2, _T("got target pos error!"));
			return TRUE;
		}
		uint32 danger = 0;
		if (bool inDangerArea = m_game.IsDangerAround(objpos.x, objpos.y, objpos.z, monster.IsGameObject(), &danger))
		{
			dangerousZone.UpdateZoneInfo(objpos.x, objpos.y, objpos.z, danger);
			if (info && info->targetCount > 1 && !IsTargetAllAtDangerZone(info))
			{
				m_game.Log(2, _T("the target is closed to dangerous, and we have other candidates, pass it"));
				UpdateFailed(monster);
				return TRUE;
			}
			else
			{
				if (!info)
					return TRUE;
			}
		}
	}*/

	return FALSE;
}
void MyQuestMgr::OnQuestAccepted(uint32 quest)
{
	lastObjectiveCompleteTicks = GetTickCount64();
	m_game.m_action.Unlock(CActionState::_QUEST_ACCEPT, quest);
}
void MyQuestMgr::OnQuestTurnedIn(uint32 quest)
{
	lastObjectiveCompleteTicks = GetTickCount64();
	m_game.m_action.Unlock(CActionState::_QUEST_SESSION, quest);
}

void MyQuestMgr::SendMail()
{
	if (m_game.m_config.m_strMailReceiver.GetLength() == 0)
		return;
	WoWGUID mail = m_game.m_object.GetGameObject(GAMEOBJECT_TYPE_MAILBOX);
	if (!mail)
		return;
	if (m_game.GetCoinage() < m_game.m_config.m_nStartSendGold)
	{
		std::list<MailItem> items;
		m_game.m_player.m_itemmanager.GetMailItem(items);
		if (items.size() == 0)//nothing to send
			return;
	}
	m_game.RunTo(mail, false, 5.f, true, false, true);
	m_game.m_player.m_mailMgr.Start(mail);
}

bool MyQuestMgr::Prepare()
{
	m_game.BuyProjectile();
	uint32 bag = m_game.GetBagSpace();
	uint32 minDur = m_game.GetMinDurability();
	if ((bag >> 16) < 2 || minDur < 3)
	{
		if ((bag >> 16) < 10)
		{
			m_game.Log(2, _T("Out of free bag space, clear them now..."));
			//pGame->ChatMessageParty(_T("MSelling"));
			m_game.SendInternalMessage(WoWGUID(), _T("MSelling"), 0);
		}
		else if (minDur < 3)
		{
			m_game.Log(2, _T("Gear almost broken, repair them now..."));
			//pGame->ChatMessageParty(_T("MSelling"));
			m_game.SendInternalMessage(WoWGUID(), _T("MSelling"), 0);
		}
		if (!m_game.Repair() && !m_game.Sell())
			m_game.Log(2, _T("cant sell/repair"));
		else
			m_game.m_profession.Upgrade();
		return true;
	}
	return false;
}
void MyQuestMgr::Repair()
{
	uint32 minDur = m_game.GetMinDurability();
	if (minDur < 3)
	{
		m_game.Log(2, _T("Gear almost broken, repair them now..."));
		m_game.SendInternalMessage(WoWGUID(), _T("MSelling"), 0);
		if (!m_game.Repair())
			m_game.Log(2, _T("cant repair"));
	}
}

void MyQuestMgr::Run()
{
	m_game.SetMonsterExclusive(this);
	do 
	{
		QuestAction lastaction = Run(QuestAction::ACCEPT | QuestAction::START | QuestAction::TURNIN, false);
		if (lastaction == QuestAction::ACCEPT || lastaction == QuestAction::TURNIN)
		{
			if (!Prepare())
				m_game.BackFromBattleField();
		}
		if (m_game.IsGameEnd())
			break;
		if (m_game.IsDead())
		{
			m_game.PickCorpse();
			Repair();
			m_game.TakeRest(true);
			m_game.Loot();
		}
	} while (!AllCurrentObjectiveDone(QuestAction::ACCEPT | QuestAction::START | QuestAction::TURNIN, false));
	m_game.SetMonsterExclusive(NULL);
	Clear();
	//0 quest is special
	for (map<int, MyQuest>::iterator i = quests.begin(); i != quests.end();)
	{
		if (i->first <= 0 || i->second.type == QuestType::NONE)
		{
			if (i->second.questId > 0)
				i++;
			else
				i = quests.erase(i);
		}
		else if (i->second.action & QuestAction::TURNIN)
		{
			m_game.Log(2, _T("Quest:%d is not completed at this run, delete it"), i->second.questId);
			//i = quests.erase(i);
			i++;
		}
		else
			i++;
	}
}
void MyQuestMgr::UpdateLastVisited(uint64 grid)
{
	uint32 now = GetTickCount();
	uint32 last = now - WILL_PASS_POS_TICKS;
	for (std::map<uint64, uint32>::iterator i = lastVisitedPos.zoneInfo.begin(); i != lastVisitedPos.zoneInfo.end();)
	{
		if (i->second < last)
			i = lastVisitedPos.zoneInfo.erase(i);
		else
			i++;
	}
	lastVisitedPos.zoneInfo[grid] = now;
}
void MyQuestMgr::UpdateLastVisitedNear(uint64 grid, std::map<TargetInfo*, QuestExtraInfo>& targets)
{
	uint32 now = GetTickCount();
	uint32 mapid = m_game.GetMapID();

	for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = targets.begin(); i != targets.end(); i++)
	{
		i->second.targetCount = i->first->pos.size();
		for (std::vector< TargetPos>::iterator j = i->first->pos.begin(); j != i->first->pos.end(); j++)
		{
			if (j->map != mapid)
				continue;
			if (j->error)
				continue;
			uint64 thisgrid = j->ToGrid();
			uint32 d = TargetPos::Distance2D(grid, thisgrid, 2);
			if (d < 9)
				lastVisitedPos.zoneInfo[thisgrid] = now;
		}
	}
}

void MyQuestMgr::ClearDangerZone()
{
	uint32 now = GetTickCount();
	uint32 last = now - DANGEROUS_POS_TICKS;
	for (std::map<uint64, DangerZoneInfo>::iterator i = dangerousZone.zoneInfo.begin(); i != dangerousZone.zoneInfo.end();)
	{
		if (i->second.lastUpdate < last)
			i = dangerousZone.zoneInfo.erase(i);
		else
			i++;
	}
	for (std::map<uint64, DangerZoneInfo>::iterator i = destDangerousZone.zoneInfo.begin(); i != destDangerousZone.zoneInfo.end();)
	{
		if (i->second.lastUpdate < last)
			i = destDangerousZone.zoneInfo.erase(i);
		else
			i++;
	}
}
void MyQuestMgr::ClearExcludes()
{
	for (map<WoWGUID, uint64>::iterator i = m_excludes.begin(); i != m_excludes.end();)
	{
		WoWPoint pos;
		if (!m_game.GetObjectPosition(i->first, pos))
		{
			i++;
			continue;
		}
		if (!m_game.IsDangerAround(pos.x, pos.y, pos.z, false, NULL))
			i = m_excludes.erase(i);
		else
			i++;
	}
}


QuestStatus MyQuestMgr::GetQuestStatus(uint32 quest)
{
	if (IsQuestDone(quest))
		return QuestStatus::DONE;
	std::map<int, MyQuest>::iterator i = quests.find(quest);
	if (i == quests.end())
		return QuestStatus::NOT_FOUND;
	if (i->second.log == NULL)
		return QuestStatus::NOT_START;
	uint8 state = i->second.log->StateFlags & 0x0FF;
	if (state == QuestSlotStateMask::QUEST_STATE_COMPLETE)
		return QuestStatus::COMPLETE;
	if (state == QuestSlotStateMask::QUEST_STATE_FAIL)
		return QuestStatus::FAILED;
	if (i->second.type != QuestType::ESCORT && state == QuestSlotStateMask::QUEST_STATE_NONE)
	{
		if (i->second.IsComplete(&m_game))
			return QuestStatus::COMPLETE;
	}
	if (i->second.type == QuestType::ESCORT && state == QuestSlotStateMask::QUEST_STATE_COMPLETE)
		return QuestStatus::COMPLETE;

	return QuestStatus::IN_PROGRESS;
}
QuestStatus MyQuestMgr::GetQuestOriginalStatus(uint32 quest)
{
	if (IsQuestDone(quest))
		return QuestStatus::DONE;
	std::map<int, MyQuest>::iterator i = quests.find(quest);
	if (i == quests.end())
		return QuestStatus::NOT_FOUND;
	if (i->second.log == NULL)
		return QuestStatus::NOT_START;
	uint8 state = i->second.log->StateFlags & 0x0FF;
	if (state == QuestSlotStateMask::QUEST_STATE_COMPLETE)
		return QuestStatus::COMPLETE;
	if (state == QuestSlotStateMask::QUEST_STATE_FAIL)
		return QuestStatus::FAILED;
	return QuestStatus::IN_PROGRESS;
}


void MyQuestMgr::CompleteQuest(uint32 id)
{
	TargetInfo* info = QuestDataStore::instance.quests[id].deliver;
	std::map<uint32, uint32> npcs;
	std::map<uint32, uint32> gameObjects;
	if (info->type == 1)
		npcs[info->entry] = (uint32)0;
	else if (info->type == 2)
		gameObjects[info->entry] = (uint32)0;
	WoWGUID npc;
	if (!m_game.GetSafeMonsterObject(npcs.size() == 0 ? NULL : &npcs, gameObjects.size() == 0 ? NULL : &gameObjects, &m_excludes, m_game.m_player.GetPosition(), 60.f, &npc))
		npc = RunTo(&npcs, &gameObjects, -1, -1, NULL, NULL, info->pos.begin()->x, info->pos.begin()->y, info->pos.begin()->z, 25.f, false, false, dangerousZone);
	if (npc != 0 && npc != 1)
	{
		m_game.m_player.RunTo(npc, false, 4.5f, true, false, !m_game.m_player.m_protectOther, false, false);
		m_game.m_quest.StartSession(npc);
	}
}
void MyQuestMgr::AcceptQuest(uint32 id)
{
	CompleteQuest(id);
}
void MyQuestMgr::AcceptQuest(WoWGUID& npc)
{
	m_game.m_quest.StartSession(npc);
}
void MyQuestMgr::StartSession(const WoWGUID& npc)
{
	m_game.m_quest.StartSession(npc);
}

void MyQuestMgr::UpdateState()
{
	for (std::map<int, MyQuest>::iterator i = quests.begin(); i != quests.end();)
	{
		if (i->first <= 0)
		{
			i++;
			continue;
		}
		uint16 j = 0;
		for (; j < MAX_QUEST_LOG_SIZE; ++j)
		{
			if (GetQuestSlotQuestId(j) == i->second.questId)
			{
				i->second.log = &m_game.m_player.m_player->m_playerData.QuestLog[j];
				break;
			}
		}
		if (j == MAX_QUEST_LOG_SIZE)
		{
			if (i->second.log != NULL)//has turnned in
			{
				m_game.Log(2, _T("Quest %d has turned in, erased it"), i->second.questId);
				i = quests.erase(i);
				continue;
			}
		}
		else if (i->second.action == QuestAction::ACCEPT)
		{
			//only accept
			// i need the quest info to keep the quest items
			if (i->second.hasInfoed)
			{
				m_game.Log(2, _T("Quest %d only accept, erased it"), i->second.questId);
				i->second.type = QuestType::NONE;
			}
			//i = quests.erase(i);
			//continue;
		}
		i++;
	}
}
void MyQuestMgr::UpdateObjectiveState()
{
	/*for (std::map<int, MyQuest>::iterator i = quests.begin(); i != quests.end();)
	{
		//if (i->second.log == NULL)
		//	continue;
		if (!(i->second.action & QuestAction::TURNIN) && i->second.IsComplete(&m_game))//not turn in right now, the quest is finished
		{
			//cant erase this quest, because if it has quest items, we need check those items' to keep in bag
			//m_game.Log(2, _T("UpdateObjectiveState erase quest :%d"), i->first);
			//i = quests.erase(i);
			//continue;
		}
		i++;
	}*/
}

//////////////////////////////////////////////////////////////////////
TargetInfo* MyQuestMgr::GetDummy()
{
	dummy.entry = 0;
	dummy.type = 0;
	TargetPos pos;
	uint32 map;
	m_game.GetPosition(&pos.x, &pos.y, &pos.z, NULL, &map);
	pos.map = map;
	dummy.pos.clear();
	dummy.pos.push_back(pos);
	return &dummy;
}
bool MyQuestMgr::IsQuestDone(uint32 quest)
{
	if (DBStore::g_instance.m_QuestV2Store.HasRecord(quest))
	{
		uint16 bit = DBStore::g_instance.m_QuestV2Store[quest]->UniqueBitFlag - 1;
		uint64 value = m_game.m_player.m_player->m_activePlayerData.QuestCompleted[bit >> 6];
		return (uint64(1) << (bit & 0x03F)) & value;
	}
	return false;
}
#include "../WeaponMaster.h"
bool MyQuestMgr::IsTaskDone(MyQuest& task)
{
	if (task.type == QuestType::REPEATABLE_QUEST)
		return m_game.m_player.m_itemmanager.GetItemCount(task.objectiveId) >= task.extraValue;
	if (task.type == QuestType::NORMAL || task.type == QuestType::PARTIAL || task.type == QuestType::FOLLOW || task.type == QuestType::ESCORT)
	{
		if (task.questId <= 0)
			return false;
		return IsQuestDone(task.questId);
	}
	else if (task.type == QuestType::HEARTHSTONE)
	{
		TargetInfo* target = &QuestDataStore::instance.creatures[task.objectiveId];
		const TargetPos& pos = *target->pos.begin();
		if (pos.map == m_game.m_world.m_home.map
			&& fabs(pos.x - m_game.m_world.m_home.x) < 50.f
			&& fabs(pos.y - m_game.m_world.m_home.y) < 50.f)
			return true;
	}
	else if (task.type == QuestType::FLIGHTMASTER)
	{
		if (m_game.m_taxi.IsTaxiNodeKnown(task.extraValue))
			return true;
	}
	else if (task.type == QuestType::FLYTO)
	{
		const TaxiNodesEntry* from = DBStore::g_instance.m_TaxiNodesStore.LookupEntry(task.objectiveId);
		if (!from)
			return true;
		const TaxiNodesEntry* to = DBStore::g_instance.m_TaxiNodesStore.LookupEntry(task.extraValue);
		if (!to)
			return true;
		
		return m_game.m_player.GetTrueDistance2d(to->Pos[0], to->Pos[1]) < m_game.m_player.GetTrueDistance2d(from->Pos[0], from->Pos[1]);
	}
	else if (task.type == QuestType::TRAIN_SPELL)
	{
		return !m_game.HasSpellToLearn();
	}
	else if (task.type == QuestType::TRAIN_WEAPON)
	{
		if (m_game.GetCoinage() < 1000)
			return true;
		return !CWeaponMaster::instance.HasSkillToLearn(m_game, task.objectiveId);
	}
	else if (task.type == QuestType::TRAIN_PROFESSION)
	{
		return !m_game.m_profession.HasSkillToLearn(task.extraValue);
	}
	else if (task.type == QuestType::MONSTER_LEVEL)
	{
		return m_game.GetLevel() >= task.level;
	}
	else if (task.type == QuestType::FARM_ITEM || task.type == QuestType::AUCTION_ITEM)
	{
		if (task.questId > 0 && IsQuestDone(task.questId))
			return true;
		return m_game.m_player.m_itemmanager.GetItemCount(task.objectiveId) >= task.extraValue;
	}
	else if (task.type == QuestType::BUY_ITEM)
	{
		return m_game.IsBuyItemComplete(task.extraValue, task.extraValue2);
	}
	return false;
}

uint16 MyQuestMgr::FindQuestSlot(uint32 quest_id) const
{
	for (uint16 i = 0; i < MAX_QUEST_LOG_SIZE; ++i)
		if (GetQuestSlotQuestId(i) == quest_id)
			return i;

	return MAX_QUEST_LOG_SIZE;
}

uint32 MyQuestMgr::GetQuestSlotQuestId(uint16 slot) const
{
	return m_game.m_player.m_player->m_playerData.QuestLog[slot].QuestID;
}

uint32 MyQuestMgr::GetQuestSlotState(uint16 slot)   const
{
	return m_game.m_player.m_player->m_playerData.QuestLog[slot].StateFlags;
}

uint16 MyQuestMgr::GetQuestSlotCounter(uint16 slot, uint8 counter) const
{
	if (counter < MAX_QUEST_COUNTS)
	{
		return m_game.m_player.m_player->m_playerData.QuestLog[slot].ObjectiveProgress[counter];
	}
	return 0;
}

uint32 MyQuestMgr::GetQuestSlotTime(uint16 slot) const
{
	return m_game.m_player.m_player->m_playerData.QuestLog[slot].EndTime;
}

//////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////
void MyQuestMgr::GatherObjectives(uint8 action, std::map<TargetInfo*, QuestExtraInfo>& targets, std::map<TargetInfo*, QuestExtraInfo>& follow)
{
	uint32 merchantEntry = 0;
	if (readyForMerchant == 2)
	{
		WoWGUID npc = m_game.m_object.GetSpecialMerchant(UNIT_NPC_FLAG_REPAIR);
		if (npc.IsEmpty())
			npc = m_game.m_object.GetSpecialMerchant(UNIT_NPC_FLAG_VENDOR);
		if (!npc.IsEmpty())
			merchantEntry = m_game.m_object.GetObjectEntryId(npc);
		else
		{
			float d1 = FLT_MAX;
			float d2 = FLT_MAX;
			if (m_game.m_repairNpc)
			{
				TargetInfo& info = QuestDataStore::instance.creatures[m_game.m_repairNpc];
				d1 = m_game.m_player.GetDistance2d(info.pos[0].x, info.pos[0].y);
			}
			if (m_game.m_repairNpc2)
			{
				TargetInfo& info = QuestDataStore::instance.creatures[m_game.m_repairNpc2];
				d2 = m_game.m_player.GetDistance2d(info.pos[0].x, info.pos[0].y);
			}
			if (d1 < d2 && d1 < 80.f)
				merchantEntry = m_game.m_repairNpc;
			if (d2 < d1 && d2 < 80.f)
				merchantEntry = m_game.m_repairNpc2;
		}
	}

	for (std::map<int, MyQuest>::iterator i = quests.begin(); i != quests.end(); i++)
	{
		if (!(i->second.action & action))
			continue;
		if (i->second.type == QuestType::NONE)
			continue;
		if (i->second.type == QuestType::USEHEARTHSTONE)
		{
			if (m_game.UseHomeStone())
			{
				i->second.type = QuestType::NONE;
				//must return here,
				//otherwise may in this routine record the old place info, like  repair merchant
				targets.clear();
				follow.clear();
				UpdateState();
				return;
			}
			else
			{
				WoWGUID attackme;
				if (!(attackme = m_game.NeedAssistAllMonsters(true)).IsEmpty())
					m_game.Attack(attackme, NULL, FALSE);
				else
					Sleep(100);
				continue;
			}
		}
		if (IsTaskDone(i->second))
		{
			if (i->second.type == QuestType::FARM_ITEM && i->second.questId > 0)
			{
				m_game.Log(3, _T("Farm item for quest:%d is done"), i->second.questId);
				i->second.questId = 0x80FFFFFE;
			}
			i->second.type = QuestType::NONE;
			m_game.Log(3, _T("Gather Quest: task done  quest: %d, object:%d"), i->second.questId, i->second.objectiveId);
			continue;
		}
		if (i->second.log != NULL && !i->second.hasInfoed)
			m_game.m_quest.QueryQuest(0, i->second.questId);
		if ((action & QuestAction::ACCEPT) && (i->second.action & QuestAction::ACCEPT))
		{
			if (i->second.type == QuestType::HEARTHSTONE)
			{
				targets[&QuestDataStore::instance.creatures[i->second.objectiveId]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else if (i->second.type == QuestType::TRAIN_WEAPON || i->second.type == QuestType::TRAIN_PROFESSION)
			{
				targets[&QuestDataStore::instance.creatures[i->second.objectiveId]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else if (i->second.type == QuestType::TRAIN_SPELL)
			{
				if (m_game.m_trainerNpc)
					targets[&QuestDataStore::instance.creatures[m_game.m_trainerNpc]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				else
					targets[GetDummy()] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else if (i->second.type == QuestType::TAKETRANSPORT)
			{
				targets[GetDummy()] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else if (i->second.type == QuestType::FLIGHTMASTER)
			{
				targets[&QuestDataStore::instance.creatures[i->second.objectiveId]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else if (i->second.type == QuestType::FLYTO)
			{
				targets[GetDummy()] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else if (i->second.type == QuestType::BUY_ITEM)
			{
				targets[&QuestDataStore::instance.creatures[i->second.objectiveId]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else if (i->second.type == QuestType::FARM_ITEM)
			{
				std::map<TargetInfo*, QuestExtraInfo>* targetset = &targets;
				if (i->second.type == QuestType::FOLLOW)
					targetset = &follow;
				if (i->second.extraValue2)// the target
					(*targetset)[&QuestDataStore::instance.creatures[i->second.extraValue2]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_ITEM, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				else
				{
					std::set<TargetInfo*>* infoes = &QuestDataStore::instance.items[i->second.objectiveId];
					for (std::set<TargetInfo*>::iterator k = infoes->begin(); k != infoes->end(); k++)
						(*targetset)[*k] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_ITEM, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				}
				continue;
			}
			else if (i->second.type == QuestType::AUCTION_ITEM)
			{
				if (m_game.m_auctioneer)
					targets[&QuestDataStore::instance.creatures[m_game.m_auctioneer]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				continue;
			}
			else
			{
				if (i->second.log == NULL && m_game.GetLevel() >= i->second.minlevel)
				{

					QuestInfo* questInfo = IsPrevQuestDone(i->second);
					if (!questInfo)
						continue;
					TargetInfo* info = questInfo->source;
					if (info)
					{
						if (info->type != 3)
						{
							if (i->second.extraValue && i->second.action == QuestAction::ACCEPT)//only accept action and has extravalue, we use extravalue, like quest The Islander,1718
								targets[&QuestDataStore::instance.creatures[i->second.extraValue]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, i->second.objectiveId, 0, i->second.extraValue2);
							else
								targets[info] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, info->entry, i->second.extraValue, i->second.extraValue2);
						}
						else
						{
							//item trigger 
							uint8 bag, slot;
							WoWGUID item = m_game.m_player.m_itemmanager.GetItemFromInventory(info->entry, bag, slot);
							if (!item.IsEmpty())
							{
								m_game.m_action.Reset(CActionState::_QUEST_SESSION);
								ByteBuffer data;
								data << item;
								data << i->second.questId;
								data.WriteBit(1);
								data.FlushBits();
								m_game.SendPacket(CMSG_QUEST_GIVER_QUERY_QUEST, data);
								m_game.m_action.Lock();
								UpdateState();
							}
							else
							{
								i->second.type = QuestType::NONE;
								continue;
							}
						}
					}
				}
			}
		}
		//QueryQuest failed?
		if (i->second.log != NULL && !i->second.hasInfoed)
		{
			m_game.Log(3, _T("quest detail not get :%d"), i->second.questId);
			continue;
		}
		if ((action & QuestAction::TURNIN) && (i->second.action & QuestAction::TURNIN))
		{
			if (i->second.IsComplete(&m_game))
			{
				TargetInfo* info = QuestDataStore::instance.quests[i->second.questId].deliver;
				if (info)
					targets[info] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::TURNIN, QUEST_OBJECTIVE_TALKTO, info->entry, i->second.extraValue, i->second.extraValue2);
			}
		}
		if (readyForMerchant == 2 && merchantEntry)//need to sell something before we fighting again
			continue;

		if (!(action & QuestAction::START) || !(i->second.log != NULL || i->second.type == QuestType::MONSTER_LEVEL) || !(i->second.action & QuestAction::START))
		{
			m_game.Log(3, _T("quest action is not @START or quest log empty :%d"), i->second.questId);
			continue;
		}
		if (i->second.type == QuestType::MONSTER_LEVEL)
		{
			if (m_game.GetLevel() < i->second.level)
			{
				targets[&QuestDataStore::instance.creatures[i->second.objectiveId]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_MONSTER, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				if (i->second.extraValue)
					targets[&QuestDataStore::instance.creatures[i->second.extraValue]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_MONSTER, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
				if (i->second.extraValue2)
					targets[&QuestDataStore::instance.creatures[i->second.extraValue2]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_MONSTER, i->second.objectiveId, i->second.extraValue, i->second.extraValue2);
			}
			continue;
		}
		if (i->second.type == QuestType::ESCORT && i->second.log && (i->second.log->StateFlags & 0x0FF) == 0)//otherwise failed or completed
		{
			Escort(i->second.questId, i->second.objectiveId);
			continue;
		}

		for (list<QuestObjective>::iterator j = i->second.objectives.begin(); j != i->second.objectives.end(); j++)
		{
			if (IsObjectiveComplete(&m_game, i->second.log, &(*j)))
			{
				m_game.Log(3, _T("quest objective done quest :%d, objective:%d"), i->second.questId, j->ObjectID);
				continue;
			}
			if (j->Amount)
			{
				std::map<TargetInfo*, QuestExtraInfo>* targetset = &targets;
				if (i->second.type == QuestType::FOLLOW)
					targetset = &follow;
				if (j->Type == QUEST_OBJECTIVE_MONSTER)
					(*targetset)[&QuestDataStore::instance.creatures[j->ObjectID]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_MONSTER, j->ObjectID, i->second.extraValue, i->second.extraValue2);
				else if (j->Type == QUEST_OBJECTIVE_ITEM)
				{
					std::set<TargetInfo*>* infoes = &QuestDataStore::instance.items[j->ObjectID];
					for (std::set<TargetInfo*>::iterator k = infoes->begin(); k != infoes->end(); k++)
					{
						if ((*k)->type == 2 && (*k)->entry == 2054)//Îý¿ó quest 347 Rethban Ore
							continue;;
						(*targetset)[*k] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_ITEM, j->ObjectID, i->second.extraValue, i->second.extraValue2);
					}
				}
				else if (j->Type == QUEST_OBJECTIVE_GAMEOBJECT)
					(*targetset)[&QuestDataStore::instance.gameObjects[j->ObjectID]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_GAMEOBJECT, j->ObjectID, i->second.extraValue, i->second.extraValue2);
				else if (j->Type == QUEST_OBJECTIVE_AREATRIGGER)
				{
					//sometimes not all the objectId listed, like quest 287, there are 3 areatrigger can complete the quest:97, 168,169, but only 97 listed
					if (QuestDataStore::instance.areaTriggers.find(j->ObjectID) == QuestDataStore::instance.areaTriggers.end())
					{
						TargetInfo tt;
						tt.type = 4;
						tt.entry = j->ObjectID;
						TargetPos pos;
						const AreaTriggerEntry* entry = DBStore::g_instance.m_areatrigger.LookupEntry(j->ObjectID);
						pos.map = entry->ContinentID;
						pos.x = entry->Pos.X;
						pos.y = entry->Pos.Y;
						pos.z = entry->Pos.Z;
						tt.pos.push_back(pos);
						QuestDataStore::instance.areaTriggers[j->ObjectID] = tt;
					}
					(*targetset)[&QuestDataStore::instance.areaTriggers[j->ObjectID]] = QuestExtraInfo(i->second.questId, i->second.type, QuestAction::START, QUEST_OBJECTIVE_AREATRIGGER, j->ObjectID, i->second.extraValue, i->second.extraValue2);
				}
			}
		}
	}
	if (readyForMerchant == 2)
	{
		/*uint32 entry = 0;
		WoWGUID npc = m_game.m_object.GetSpecialMerchant(UNIT_NPC_FLAG_REPAIR);
		if (npc.IsEmpty())
		{
			npc = m_game.m_object.GetSpecialMerchant(UNIT_NPC_FLAG_VENDOR);
		}
		if (!npc.IsEmpty())
			entry = npc.GetEntry();*/
		if (merchantEntry)
			targets[&QuestDataStore::instance.creatures[merchantEntry]] = QuestExtraInfo(0x80FFFFFF, QuestType::REPAIR, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, merchantEntry, 0, 0);
		/*else if (m_game.m_repairNpc && m_game.m_player.m_itemmanager.GetEmptyBagSlotCount() < 12)
		{
			targets[&QuestDataStore::instance.creatures[m_game.m_repairNpc]] = QuestExtraInfo(0, QuestType::REPAIR, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, entry, 0, 0);
			if (m_game.m_repairNpc2)
				targets[&QuestDataStore::instance.creatures[m_game.m_repairNpc2]] = QuestExtraInfo(0, QuestType::REPAIR, QuestAction::ACCEPT, QUEST_OBJECTIVE_TALKTO, entry, 0, 0);
		}*/

	}
}
//only need 1 item from only 1 monster
BOOL __fastcall FastLoot(IGamePlay* pGame, const WoWGUID& monster)
{
	MyQuestMgr& questMgr = ((CGame*)pGame)->m_questMgr;
	for (std::map<int, MyQuest>::iterator i = questMgr.quests.begin(); i != questMgr.quests.end(); i++)
	{
		for (list<QuestObjective>::iterator j = i->second.objectives.begin(); j != i->second.objectives.end(); j++)
		{
			if (j->Amount == 1)
			{
				if (j->Type == QUEST_OBJECTIVE_ITEM)
				{
					std::set<TargetInfo*>* infoes = &QuestDataStore::instance.items[j->ObjectID];
					if (infoes->size() == 1 && (*infoes->begin())->type == 1)
					{
						if ((*infoes->begin())->entry == monster.GetEntry())
							return true;
					}
				}
			}
		}
	}
	return false;
}

QuestAction MyQuestMgr::Run(uint8 action, bool follow)
{
	uint64 objectiveCheckPonits = GetTickCount64();
	do
	{
		if (m_game.IsGameEnd() || m_game.IsDead())
			return (QuestAction)0;
		RemoveFailedQuests();

		std::map<TargetInfo*, QuestExtraInfo> targets;
		std::map<TargetInfo*, QuestExtraInfo> followTargets;
		GatherObjectives(action, targets, followTargets);
		if (follow)
		{
			for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = followTargets.begin(); i != followTargets.end(); i++)
				targets[i->first] = i->second;
			followTargets.clear();
		}
		info = NULL;
		TargetPos* dest = GetClosestPos(targets, &info);
		if (!dest)
		{
			if (targets.size() > 0)
				m_game.Log(2, _T("all targets are visited!"));
			else
			{
				m_game.Log(2, _T("Quest Objective run: no dest found!"));
				Sleep(100);
				break;
			}
		}
		if (info)
		{
			if (quests[info->questId].callback)
			{
				if (quests[info->questId].callback->RunObjetive(&m_game, info->action, info->objectiveType, info->objectId))
					continue;
			}
		}
		std::map<uint32, uint32> monsters;
		std::map<uint32, uint32> gameObjects;
		std::map<uint32, uint8> gameObjectsObjective;
		std::map<uint32, uint32> gameObjectObjectiveId;
		std::map<uint32, uint32> monsterObjectiveId;
		for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = targets.begin(); i != targets.end(); i++)
		{
			if (i->first->type == 1)
			{
				monsters[i->first->entry] = (uint32)0;
				monsterObjectiveId[i->first->entry] = i->second.objectId;
			}
			else if (i->first->type == 2)
			{
				gameObjects[i->first->entry] = (uint32)0;
				gameObjectsObjective[i->first->entry] = i->second.objectiveType;
				gameObjectObjectiveId[i->first->entry] = i->second.objectId;
			}
		}
		if (!follow)
		{
			for (std::map<TargetInfo*, QuestExtraInfo>::iterator i = followTargets.begin(); i != followTargets.end(); i++)
			{
				if (i->first->type == 1)
				{
					monsters[i->first->entry] = (uint32)1;
					monsterObjectiveId[i->first->entry] = i->second.objectId;
				}
				else if (i->first->type == 2)
				{
					gameObjects[i->first->entry] = (uint32)1;
					gameObjectsObjective[i->first->entry] = i->second.objectiveType;
					gameObjectObjectiveId[i->first->entry] = i->second.objectId;
				}
			}
		}

		uint32 danger = 0;
		if (dest && info && info->atDanger == 0 && m_game.IsDangerAround(dest->x, dest->y, dest->z, true/*using large area*/, &danger))
		{
			dangerousZone.UpdateZoneInfo(dest, danger);
			destDangerousZone.UpdateZoneInfo(dest, danger);
			if (!IsTargetAllAtDangerZone(info))
			{
				m_game.Log(2, _T("dest is closed to dangerous, and we have other candidates, pass it"));
				dest = NULL;//check some interesting monster/object around me
				//continue;
			}
		}
		if (dest == NULL && monsters.size() == 0 && gameObjects.size() == 0)
		{
			if (m_game.NeedAssist(true).IsEmpty())
			{
				m_game.Log(2, _T("all objective done, sleep some ticks"));
				UpdateObjectiveState();
				Sleep(100);
				break;
			}
		}
		if (info)
			m_game.Log(2, _T("Do quest: %d objective: %d, action: %d"), info->questId, info->objectId, info->action);
		else
			m_game.Log(2, _T("Do quest no extra info, objective count£º%d, dest: %x"), monsters.size() + gameObjects.size(), dest);

		WoWGUID guid;
		//WoWGUID lastTarget;
		int resultType = 0;
		BOOL bBreak = false;
		BOOL aroundDest = false;
		const WorldPosition& pos = m_game.m_player.GetPosition();
		uint32 npctype = 0;
		BOOL inDangerArea = FALSE;
		BOOL resultDangerous = FALSE;
		WoWPoint objpos;
		uint32 notMainObjectId = 0;

		//ensure we have not null dest, make the group invitation thread safe
		if (dest)
			currentTargetPos = dest;

		if (info && (info->questType == QuestType::NORMAL || info->questType == QuestType::ESCORT)
			&& (info->targetCount == 1)
			&& (info->action == QuestAction::START || info->action == QuestAction::ACCEPT))
			groupQuestRun = info->questId;
		else
			groupQuestRun = 0;
		if (groupedQuestId && groupQuestRun != groupedQuestId && !m_game.GetGroup().id.IsEmpty())
			m_game.LeaveGroup();

		if (groupQuestRun && dest && AroundDest(dest, pos))
			atQuestPosition = true;
		else
			atQuestPosition = false;

		bool runtopos = !info
			|| (targets.size() == 1 && targets.begin()->first->pos.size() < 2)
			|| info->objectiveType == QUEST_OBJECTIVE_AREATRIGGER
			|| info->targetCount == 1
			|| info->action == 1 || info->action == 4;//accept or complete

		while (!(guid = m_game.NeedAssistAllMonsters(true)).IsEmpty() ||
			((dest == NULL || aroundDest)
				? resultType = 0, (aroundDest && ((info && (info->targetCount == 1 || IsTargetAllAtDangerZone(info))) || (monsters.size() + gameObjects.size() == 1))
					? m_game.m_object.GetClosestMonsterObject(monsters.size() == 0 ? NULL : &monsters, gameObjects.size() == 0 ? NULL : &gameObjects, m_game.m_player.GetPosition(), NULL, NULL, 10000, &guid, this)//something attack me or refreshed objective
					: m_game.GetSafeMonsterObject(monsters.size() == 0 ? NULL : &monsters, gameObjects.size() == 0 ? NULL : &gameObjects, &m_excludes, m_game.m_player.GetPosition(), 60.f, &guid))
				: (((monsters.size() + gameObjects.size() > 0)
					&& (((monsters.size() + gameObjects.size() == 1) || (info && IsTargetAllAtDangerZone(info)))
						? m_game.m_object.GetClosestMonsterObject(monsters.size() == 0 ? NULL : &monsters, gameObjects.size() == 0 ? NULL : &gameObjects, m_game.m_player.GetPosition(), NULL, NULL, 10000, &guid, this)
						: m_game.GetSafeMonsterObject(monsters.size() == 0 ? NULL : &monsters, gameObjects.size() == 0 ? NULL : &gameObjects, &m_excludes, m_game.m_player.GetPosition(), 60.f, &guid)))
					|| (guid = RunTo(monsters.size() == 0 ? NULL : &monsters, gameObjects.size() == 0 ? NULL : &gameObjects, -1, -1, &m_excludes, &resultType, dest->x, dest->y, dest->z, runtopos ? m_game.GetRange() : 15.f, info && info->targetCount > 1 && info && info->atDanger == 0, info && info->targetCount == 1, dangerousZone))._low != RUN_RESULT_SUCCEED)))
		{
			if (m_game.IsGameEnd() || m_game.IsDead())
				break;
			currentObjectId = info ? info->objectId : 0;
			QuestExtraInfo* einfo = NULL;
			if (!guid.IsEmpty())
			{
				uint32 entry = m_game.m_object.GetObjectEntryId(guid);
				//uint32 entry = guid.GetEntry();
				notMainObjectId = 0;
				if (entry)
				{
					bool gameobject = guid.IsGameObject();
					if (gameobject || guid.IsCreature())
					{
						if (!currentObjectId || entry != currentObjectId)//the info is not consistent with the target, we need update it
						{
							std::map<TargetInfo*, QuestExtraInfo>::iterator i = targets.begin();
							for (; i != targets.end(); i++)
							{
								if (i->first->type == 1 && !gameobject && i->first->entry == entry)
								{
									einfo = &i->second;
									break;
								}
								else if (i->first->type == 2 && gameobject && i->first->entry == entry)
								{
									einfo = &i->second;
									break;
								}
							}
							if (i == targets.end())
							{
								i = followTargets.begin();
								for (; i != followTargets.end(); i++)
								{
									if (i->first->type == 1 && !gameobject && i->first->entry == entry)
									{
										einfo = &i->second;
										break;
									}
									else if (i->first->type == 2 && gameobject && i->first->entry == entry)
									{
										einfo = &i->second;
										break;
									}
								}
							}
						}
						else
							einfo = info;
					}
					if (einfo && info && currentObjectId != einfo->objectId)
					{
						notMainObjectId = einfo->objectId;;
						info = einfo;
						if (quests[info->questId].callback)
						{
							if (quests[info->questId].callback->RunObjetive(&m_game, info->action, info->objectiveType, info->objectId))
								break;
						}
					}
				}
				/*if (guid == lastTarget)
				{
					m_game.Log(5, _T("got same result with last time"));
					Sleep(1000);
				}
				lastTarget = guid;*/
				m_game.Log(5, _T("got result :%d, %I64x %I64x"), resultType, guid._high, guid._low);

				if (!aroundDest && (!info || info->objectiveType != QUEST_OBJECTIVE_AREATRIGGER) && dest && AroundDest(dest, pos))
					aroundDest = true;

				bool alreadyInDanger = false;
				BOOL creature = guid.IsCreature();
				//if (resultType == 1)
				if (entry)//creature or gameobject
				{
					if (!creature || m_game.m_object.GetUnitTarget(guid).IsEmpty())
					{
						//dont update those unique monster
						if (!einfo || einfo->targetCount > 1)
						{
							if (!(m_game.GetObjectPosition(guid, objpos)))
							{
								m_game.Log(2, _T("got target pos error!"));
								break;
							}
							uint32 danger = 0;
							if (inDangerArea = m_game.IsDangerAround(objpos.x, objpos.y, objpos.z, guid.IsGameObject(), &danger))
							{
								dangerousZone.UpdateZoneInfo(objpos.x, objpos.y, objpos.z, danger);
								if (dest && aroundDest)
									alreadyInDanger = destDangerousZone.UpdateZoneInfo(dest, danger);
								//if (!alreadyInDanger && (!info || !IsTargetAllAtDangerZone(info)))
								if (alreadyInDanger)
								{
									//as we eventually face the danger...
									m_game.Log(2, _T("as we eventually face the danger.."));
								}
								else if (einfo && !IsTargetAllAtDangerZone(einfo))
								{
									m_game.Log(2, _T("the target is closed to dangerous, and we have other candidates, pass it"));
									UpdateFailed(guid);
									resultType = 0;
									inDangerArea = FALSE;
									resultDangerous = FALSE;
									continue;
									//break;
								}
								else
								{
									m_game.Log(2, einfo ? _T("einfo is not null, seems not easy target left") : _T("einfo is null"));
									if (!einfo)
										break;
								}
							}
						}
					}
				}
				if (guid.IsGameObject())
				{
					m_game.TakeRest(true);
					m_game.m_object.ResetMonsterDiedCount();
					uint32 entry = m_game.m_object.GetObjectEntryId(guid);
					std::map<uint32, uint8>::iterator i = gameObjectsObjective.find(entry);
					WoWGUID runresult = m_game.m_player.RunTo(guid, false, 3.f, true, false, !m_game.m_player.m_protectOther, false, !info || !alreadyInDanger || !notMainObjectId || info->targetCount > 1 || info->action != 2);
					m_game.Log(2, _T("run to object got result:%x"), runresult);
					if (runresult == RUN_RESULT_DANGER_AROUND)
						resultDangerous = TRUE;
					else if (runresult == RUN_RESULT_SUCCEED)
					{
						if (i == gameObjectsObjective.end() || i->second != QUEST_OBJECTIVE_ITEM)
						{
							m_game.Dismount();
							m_game.m_quest.StartSession(guid);
						}
						else
							m_game.Loot(guid);
					}
					else if (runresult.IsCreature())
					{
						guid = runresult;
						creature = true;
					}
				}
				if (creature)
				{
					uint32 flag, flag2, flag3, npcFlag, npcFlag2, dyncFlag;
					if (m_game.m_object.GetUnitFlags(guid, flag, flag2, flag3, npcFlag, npcFlag2, dyncFlag))
						m_game.Log(5, _T("got unit flags:%x flags2:%x flag3:%x npcFlag:%x npcFlag2:%x dyncFlags:%x"), flag, flag2, flag3, npcFlag, npcFlag2, dyncFlag);
					if (m_game.IsAttackable(guid))
					{
						//m_game.TakeRest(true);
						//if tapped, the state is not ok but its attacking me
						if (m_game.m_object.IsUnitStateAttackable(guid) || m_game.NeedAssistAllMonsters(true) == guid)
						{
							m_game.m_object.ResetMonsterDiedCount();
							if (groupQuestRun && guid.GetEntry() == info->objectId)
								atQuestPosition = true;
							int attackresult = m_game.Attack(guid, FastLoot, (info && info->targetCount == 1 && info->action == 2) || alreadyInDanger);
							m_game.Log(2, _T("got attack result:%d"), attackresult);
							if (attackresult == ATTACK_RESULT_DANGEROUS)
								resultDangerous = TRUE;
							else if (attackresult == ATTACK_RESULT_PATH_ERROR || attackresult == ATTACK_RESULT_CANT_ATTACK)
							{
								UpdateFailed(guid);
								resultType = 0;
								inDangerArea = FALSE;
								resultDangerous = FALSE;
								continue;
							}
						}
						else
						{
							m_game.Log(2, _T("unit state is not correctly, please check"));
							Sleep(100);
						}
						QuestExtraInfo* extraInfo = GetCreatureExtraInfo(guid.GetEntry(), targets, followTargets);
						if (extraInfo)
						{
							if (extraInfo->questType == QuestType::MONSTER_LEVEL)
							{
								npctype = 1;
								if (m_game.GetLevel() >= quests[extraInfo->questId].level)
								{
									quests[extraInfo->questId].type = QuestType::NONE;
									bBreak = true;
								}
							}
						}
					}
					else
					{
						//as we correct the info object, the function below may not necessary
						QuestExtraInfo* extraInfo = GetCreatureExtraInfo(guid.GetEntry(), targets, followTargets);
						//ASSERT(extraInfo);
						//ASSERT(extraInfo == info);
						if (!extraInfo)
						{
							m_game.Log(2, _T("not found extra info!!!"));
							break;
						}
						if (quests[extraInfo->questId].type == QuestType::HEARTHSTONE)
						{
							m_game.m_player.RunTo(guid, false, 2.f, true, false, !m_game.m_player.m_protectOther, false, false);
							m_game.m_npc.BindHearthStone(guid);
							//if (quests.find(extraInfo->questId) != quests.end())
							//	quests[extraInfo->questId].type = QuestType::NONE;
						}
						else if (quests[extraInfo->questId].type == QuestType::TRAIN_SPELL
							|| quests[extraInfo->questId].type == QuestType::TRAIN_WEAPON
							|| quests[extraInfo->questId].type == QuestType::TRAIN_PROFESSION)
						{
							if (quests[extraInfo->questId].type == QuestType::TRAIN_SPELL)
								m_game.Train(false);
							else if (quests[extraInfo->questId].type == QuestType::TRAIN_WEAPON)
								m_game.TrainWeapon(extraInfo->objectId);
							else if (quests[extraInfo->questId].type == QuestType::TRAIN_PROFESSION)
								m_game.TrainProfession(extraInfo->extraValue, extraInfo->objectId, extraInfo->extraValue2);
							quests[extraInfo->questId].type = QuestType::NONE;
						}
						else if (extraInfo->questType == QuestType::BUY_ITEM)
						{
							m_game.Buy(extraInfo->objectId, extraInfo->extraValue, extraInfo->extraValue2);
						}
						else if (extraInfo->questType == QuestType::REPAIR)
						{
							m_game.BackFromBattleField();
							readyForMerchant = 0;
							if (quests.find(extraInfo->questId) != quests.end())
								quests[extraInfo->questId].type = QuestType::NONE;
						}
						else if (extraInfo->questType == QuestType::AUCTION_ITEM)
						{
							m_game.Auction(extraInfo->objectId, extraInfo->extraValue, extraInfo->extraValue2);
						}
						else if (extraInfo->questType == QuestType::FLIGHTMASTER)
						{
							m_game.m_taxi.EnableNode(extraInfo->extraValue);
						}
						else
						{
							if (extraInfo->objectiveType == QUEST_OBJECTIVE_ITEM)//buy item
							{
								m_game.m_player.RunTo(guid, false, 3.f, true, false, !m_game.m_player.m_protectOther, false, false);
								m_game.m_npc.Start(guid, false, true);
								Sleep(200);
							}
							else
							{
								if (extraInfo->questType == QuestType::ESCORT && (!guid.IsCreature() || !m_game.m_object.IsNpcHasFlag(guid, (NPCFlags)(UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER))))
								{
									m_game.Log(2, _T("the escort npc not get the right status!!!"));
									Sleep(200);
									continue;
								}
								if (m_game.RunTo(guid, false, 3.f, true, false, false) == RUN_RESULT_SUCCEED)
									m_game.m_quest.StartSession(guid);
							}
						}
						npctype = 2;
						bBreak = true;
					}
				}
				else if (guid == RUN_RESULT_DANGER_AROUND)//next pos danger
				{
					inDangerArea = TRUE;
					bool alreadyInDanger = false;
					if (dest)
						alreadyInDanger = destDangerousZone.UpdateZoneInfo(dest, 0);
					bBreak = true;
					/*if (!alreadyInDanger)
					{
						m_game.Log(2, _T("next step is dangerous, try other runs"));
						break;
					}
					WoWGUID monster = m_game.m_monsterGrid.GetFirstUnit(dangerPos.x, dangerPos.y, dangerPos.z, DEFAULT_DANGER_RADIUS);
					if (!monster.IsEmpty() && m_game.IsAttackable(monster) && m_game.m_object.IsUnitStateAttackable(monster))
						m_game.Attack(monster);
						*/
				}
				else if (guid == RUN_RESULT_ENDPOINT_POLY_ERROR || guid == RUN_RESULT_PATH_ERROR)//end point  path error
				{
					dest->error = 1;
					Sleep(200);
					break;
				}
				else if (guid == RUN_RESULT_CROSSING_BORDER)
				{
					if (!m_game.m_action.Lock(CActionState::_CHANGEAREA_BY_RUN))
						m_game.Log(5, _T("wait crossing border timeout!"));
					continue;
				}
				else if (guid == RUN_RESULT_INTERRUPTED)
				{
					continue;
				}
				else
				{
					m_game.Log(5, _T("unknown run target:%I64x %I64x!!!"), guid._high, guid._low);
					Sleep(50);
					break;
				}
			}
			else
			{
				m_game.Log(2, _T("Quest Run: Run Error!"));
				if (dest)
					dest->error = 1;
				Sleep(100);
				break;
			}
			if (resultDangerous)
			{
				if (m_game.m_object.GetMonsterDiedCount() == 0)
				{
					dangerousZone.UpdateZoneInfo(objpos.x, objpos.y, objpos.z, danger);
					if (dest && aroundDest)
						destDangerousZone.UpdateZoneInfo(dest, danger);
					if (info && /*!notMainObjectId &&*/ !IsTargetAllAtDangerZone(info))
					{
						m_game.Log(2, _T("after failed to kill the emenies and the target has other candidates, we select pass it"));
						UpdateFailed(guid);
						resultType = 0;
						inDangerArea = FALSE;
						resultDangerous = FALSE;
						continue;
					}
					else
					{
						m_game.Log(2, info ? _T("info is not null, seems not easy target left") : _T("info is null"));
						if (!info)
							break;
						Sleep(100);
					}
				}
			}

			//
			m_game.OpenLootableItem();
			m_game.AutoEquip();
			SendMail();
			if (npctype == 1)
				Prepare();
			else if (npctype == 2 && readyForMerchant == 1)
				readyForMerchant = 2;
			//m_game.BackFromBattleField();
			m_game.Train(true);
			if (bBreak)
				break;
			if (lastObjectiveCompleteTicks > objectiveCheckPonits)
			{
				objectiveCheckPonits = lastObjectiveCompleteTicks;
				UpdateObjectiveState();
				break;
			}
			if (aroundDest)
			{
				if (monsters.size() + gameObjects.size() == 0)
					break;
			}
		}
		if (guid == RUN_RESULT_SUCCEED)
		{
			if (!aroundDest && (!info || (info->objectiveType != QUEST_OBJECTIVE_AREATRIGGER && !notMainObjectId)) && dest && AroundDest(dest, pos))
				aroundDest = true;

			if (info && !notMainObjectId)
			{
				if (info->objectiveType == QUEST_OBJECTIVE_AREATRIGGER)
				{
					m_game.m_world.AreaTrigger(info->objectId, true);
					Sleep(100);
				}
				else if (info->questType == QuestType::TAKETRANSPORT)
				{
					Transport::instance.Take(m_game, info->objectId, info->extraValue);
					//has recreate quests, objects, must update here
					UpdateState();
					quests[info->questId].type = QuestType::NONE;
				}
				else if (info->questType == QuestType::FLYTO)
				{
					m_game.m_taxi.FlyTo(info->objectId, info->extraValue);
					quests[info->questId].type = QuestType::NONE;
				}
				else if (quests[info->questId].type == QuestType::TRAIN_SPELL)
				{
					m_game.Train(false);
					quests[info->questId].type = QuestType::NONE;
				}
				else if (info->questType == QuestType::ESCORT || ((info->objectiveType == QUEST_OBJECTIVE_MONSTER || info->objectiveType == QUEST_OBJECTIVE_GAMEOBJECT || info->objectiveType == QUEST_OBJECTIVE_ITEM) && info->targetCount == 1))
				{
					m_game.Log(2, _T("Waiting target respawn...!"));
					//check if we need grouped
					WoWGUID players[10];
					float distance[10];
					list<LPCTSTR> excludes;
					uint32 len = 10;
					uint64 now = GetTickCount64();
					if ((len = m_game.GetClosestPlayer(players, distance, len, excludes)) > 0 && now - lastGroupInvitingMsg > 60000 && m_game.GetGroup().id.IsEmpty())
					{
						//i want to join someone's group
						int msglen = now % 3 + 1;
						std::string msg = msglen == 1 ? "1" : (msglen == 2 ? "11" : "111");
						m_game.m_chatMgr.Say(msg);
						lastGroupInvitingMsg = now;
					}

					if (monsters.size() + gameObjects.size() == 1)
					{
						if (monsters.size() == 1)
						{
							m_game.m_action.Reset(CActionState::ActionType::_WAITING_UNIT_RESPAWN, monsters.begin()->first);
							m_game.m_action.Lock(200);
						}
						else
						{
							m_game.m_action.Reset(CActionState::ActionType::_WAITING_GAMEOBJECT_RESPAWN, gameObjects.begin()->first);
							m_game.m_action.Lock(200);
						}
					}
					else
						Sleep(50);
				}
				else
				{
					m_game.Log(2, _T("run to the position, but no action found, please check the character!"));
					Sleep(50);
				}
			}
			else
				Sleep(50);

		}

		if (dest == NULL)
		{
			//no dest to go, and no more objective refreshed at last dest, wait ticks
			Sleep(100);
		}
		if (!inDangerArea && (guid == RUN_RESULT_SUCCEED || aroundDest) && (info && (info->action & QuestAction::START)) && !notMainObjectId)//we run to the position but no more targets found
		{
			UpdateLastVisited(dest->ToGrid());
			UpdateLastVisitedNear(TargetPos::ToGrid(pos.x, pos.y, pos.z), targets);

		}
		if (m_game.m_object.GetMonsterDiedCount() > 0)
		{
			ClearDangerZone();
			ClearExcludes();
		}

		resultType = 0;
		inDangerArea = FALSE;
		currentObjectId = 0;

	} while (!AllCurrentObjectiveDone(action, false));
	return (QuestAction)(info ? info->action : 0);
}

//////////////////////////////////////////////////////////////////////
//
//////////////////////////////////////////////////////////////////////


#include "../Path/StepPathGenerator.h"
#include "../Path/Detour/DetourCommon.h"
class QuestRunningCallback : public InnerRunningCallback
{
public:
	QuestRunningCallback(WoWGUID& r,
		CGame& game,
		float* dst,
		map<uint32, uint32>* l,
		map<uint32, uint32>* o,
		int min,
		int max,
		map<WoWGUID, uint64>* e,
		MyDangerZoneInfo& dangerZone,
		map<WoWGUID, uint32>& g) :
		InnerRunningCallback(r),
		m_game(game), pgnext(m_game.m_cs, m_game.m_map), pos(m_game.m_player.GetPosition()), end(dst),
		lids(l), objects(o), nMinLevel(min), nMaxLevel(max), excludes(e),
		_dangerZone(dangerZone), gathered(g)
	{
	}
	void BuildPolyPath()
	{
		steerPos[0] = 0.f;
		steerPos[1] = 0.f;
		steerPos[2] = 0.f;
		onMypath = false;
		attacked = false;
		startTick = GetTickCount64();
		resultType = 0;
		result = RUN_RESULT_INITIAL;
		m_game.UpdateMonstersPositions();

		next[2] = pos.x;
		next[0] = pos.y;
		next[1] = pos.z;

		if (!pgnext.GetFilter())
		{
			pgnext.CreateFilter(m_game.m_monsterGrid);
			pgnext.BuildPolyPath(next, end);
		}
		else
		{
			//we use the last time result to help it
			pgnext.BuildPolyPathReuse(next, end);

		}
		if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_SHORTCUT && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
		{
			m_game.Log(2, _T("quest run:run to unit: Build poly path failed: %x"), pgnext.GetPathType());
		}
	}
	bool NormalCheck()
	{
		if (m_game.m_action.IsActionEnd(CActionState::_RUN))
		{
			m_game.Log(2, _T("quest run:run action ended"));
			result = RUN_RESULT_UNKNOWN_ERROR;
			return false;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("quest run:pending state, break running"));
			//result = RUN_RESULT_UNKNOWN_ERROR;
			result = RUN_RESULT_CROSSING_BORDER;
			return false;
		}
		float d = m_game.m_player.GetDistance2d(end[2], end[0]);
		WoWGUID attackme;
		if (!(attackme = (d < 40.f ? m_game.NeedAssistAllMonsters(true) : m_game.NeedAssist(true))).IsEmpty())
		{
			m_game.Log(2, _T("quest run:while we are running, we are under attack, break it!"));
			result = attackme;
			attacked = true;
			return false;
		}
		if (startTick < m_game.m_questMgr.lastObjectiveCompleteTicks)
		{
			m_game.Log(2, _T("quest run:quest objective updated, break running"));
			result = RUN_RESULT_QUEST_OBJECTIVE_UPDATED;
			return false;
		}
		if (fabsf(end[1] - pos.z) < 2.f && d < 0.5f)
		{
			result = RUN_RESULT_SUCCEED;
			return false;
		}

		WoWGUID monster;
		int targetsize = (lids ? lids->size() : 0) + (objects ? objects->size() : 0);
		//move this function here because it takes lots of time, may cause run d/c
		if (targetsize > 0 && m_game.GetSafeMonsterObject(lids == NULL || lids->size() == 0 ? NULL : lids, objects == NULL || objects->size() == 0 ? NULL : objects, excludes, m_game.m_player.GetPosition(), 60.f, &monster))
		{
			m_game.Log(2, _T("quest run:found monster:%I64x %I64x close to me, break patrol!"), monster._high, monster._low);
			result = monster;
			return false;
		}
		if (!m_game.IsInCombat()
			&& m_game.m_player.CanRide(false)
			&& m_game.m_player.GetSpell(m_game.m_config.m_normalmount)
			&& !(m_game.m_player.m_movement.m_mi.flags & MOVEMENTFLAG_SWIMMING)
			&& pgnext._polyLength > pgnext._heightRefIndex && (pgnext._polyLength - pgnext._heightRefIndex) > 10
			&& !m_game.IsOnMount()
			&& m_game.m_map.IsOutdoors(pos.x, pos.y, pos.z))
		{
			result = RUN_RESULT_GET_ON_MOUNT;
			return false;
		}
		return true;
	}
	bool UpdateNextStep(float& x, float& y, float& z, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		float from[VERTEX_SIZE] = { pos.y, pos.z, pos.x };
		bool flyOrSwim = false;
		bool atEndPoly = TRUE;
		if (!dtVequal(end, steerPos) && !pgnext.IsSameStartEndPoint(next, end) && (pgnext.GetPathType() == PATHFIND_INCOMPLETE ? pgnext.GetPolyLength() < 20
			: ((pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], &atEndPoly) && pgnext._steerRefIndex > 5 && pgnext.GetHeightRefIndex() > 5)
				|| (pgnext.GetPathType() != PATHFIND_NORMAL && !atEndPoly && pgnext.GetPolyLength() <= 6))))
			//|| pgnext.GetPathType() == PATHFIND_NORMAL && !atEndPoly))) this will result infinite loop -2359.733398, -2473.333252, 0.046192 -->>  -2362.473145, -2461.069580, -20.891283
		{
			pgnext.Reset();
			//float startPoint[VERTEX_SIZE];
			//dtVcopy(startPoint, next);
			//pgnext.BuildPolyPath(startPoint, end);
			m_game.UpdateMonstersPositions();
			pgnext.BuildPolyPath(next, end);
			if (pgnext.GetPathType() == PATHFIND_INCOMPLETE && pgnext.GetPolyLength() < 5 && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], &atEndPoly))
			{
				m_game.Log(2, _T("quest run: stack: at last step"));
				result = RUN_RESULT_PATH_ERROR;
				return false;
			}
			if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_SHORTCUT && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
			{
				m_game.Log(2, _T("quest run:run to unit: Build poly path failed: %x"), pgnext.GetPathType());
				result = RUN_RESULT_UNKNOWN_ERROR;
				return false;
			}
			steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
		}
		if (steerPos[0] == 0.f && steerPos[1] == 0.f && steerPos[2] == 0.f)
		{
			if (dtVequal(next, end))
			{
				y = steery = end[0];
				z = steerz = end[1];
				x = steerx = end[2];
				result = RUN_RESULT_SUCCEED;
				return true;
			}
			m_game.Log(5, _T("quest run:build point path from:%f, %f, %f to:%f, %f, %f"), next[2], next[0], next[1], end[2], end[0], end[1]);
			uint32 result2 = pgnext.BuildPointPath(next, end, steerPos);
			if (result2 == PATHFIND_NORMAL || result2 == PATHFIND_END_POINT)
			{
				if (pgnext.GetPathType() == PATHFIND_NORMAL && pgnext.GetPolyLength() == 1
					&& m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER
					&& m_game.IsSwimOrFly())
				{
					m_game.Log(5, _T("run to position:only 1 poly and we are swimming, directly use the end point"));
					dtVcopy(steerPos, end);
				}
				else
				{
					m_game.Log(5, _T("quest run to position:build point path result:%f %f %f"), steerPos[2], steerPos[0], steerPos[1]);
					if ((pgnext.GetPolyLength() < 5 || pgnext._steerRefIndex > pgnext.GetPolyLength() - 5) && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))//almost the last
					{
						//if (flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
						//	|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
						//{
						//	pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
						//	dtVcopy(steerPos, end);
						//	m_game.Log(5, _T("As we fly/swim, and we close to the dest, directly use the end point"));
						//}
					}
				}
				/*vertex_arrary tmp = Split(next, next2);
				x = tmp.value[2];
				y = tmp.value[0];
				z = tmp.value[1];*/
			}
			else
			{
				if ((flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
						|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					&& m_game.m_map.isInLineOfSight(pos.x, pos.y, pos.z + 2.f, end[2], end[0], end[1] + 2.f))
				{
					pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, directly use the end point"));
				}
				else
				{
					m_game.Log(2, _T("quest run:build point path failed:%x"), pgnext.GetPathType());
					return false;
				}
			}
		}
		else
		{
			if (pgnext._steerRefIndex == pgnext.GetPolyLength() - 1 && !dtVequal(steerPos, end) && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))
			{
				if (flyOrSwim = (m_game.IsSwimOrFly()
					|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
				{
					pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, and steer to the last, directly use the end point"));
				}
			}
		}

		float next2[VERTEX_SIZE];
		steery = next2[0] = steerPos[0];
		steerz = next2[1] = steerPos[1];
		steerx = next2[2] = steerPos[2];
		pgnext.SplitPath(next, next2, heartbeat, m_game.IsSwimOrFly() || flyOrSwim);
		//check if next step is dangerous
		/*if (danger_check && m_game.m_monsterGrid.GetLastMonsterCloseTick() > pgnext.GetBuildTick())
		{
			uint64 grid = TargetPos::ToGrid(next2[2], next2[0], next2[1]);
			uint32 danger = 0;
			if (!_dangerZone.find(grid, NULL) && m_game.IsDangerAround(next2[2], next2[0], next2[1], false, &danger))
			{
				m_game.Log(2, _T("quest run:next step is dangerous, quit run!"));
				_dangerZone.UpdateZoneInfo(grid, danger);
				result = RUN_RESULT_DANGER_AROUND;
				return false;
			}
		}*/

		if (steerPos[0] == next2[0] && steerPos[2] == next2[2])
			steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
		x = next2[2];
		y = next2[0];
		z = next2[1];
		dtVcopy(next, next2);
		return true;
	}
	bool IsInterrupted(bool& stopAtLast)
	{
		if (!NormalCheck())
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
			return true;
		}
		return FALSE;
	}
	void Interrupted(uint32 reason)
	{
		if (reason == SMSG_QUEST_UPDATE_ADD_CREDIT)
			result = RUN_RESULT_QUEST_OBJECTIVE_UPDATED;
		else if (reason == SMSG_CONNECT_TO || reason == SMSG_NEW_WORLD)
			result = RUN_RESULT_CROSSING_BORDER;
		else if (reason == SMSG_HIGHEST_THREAT_UPDATE)
			result = RUN_RESULT_COMBAT;
		else
			result = RUN_RESULT_INTERRUPTED;
	}
	bool Callback(float& nextx, float& nexty, float& nextz, float& endx, float& endy, float& endz, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
		{
			result = RUN_RESULT_UNKNOWN_ERROR;
			return false;
		}
		bool r = UpdateNextStep(nextx, nexty, nextz, steerx, steery, steerz, heartbeat);
		WorldPosition endpos;
		endpos.x = end[2];
		endpos.y = end[0];
		endpos.z = end[1];
		WorldPosition next;
		next.x = nextx;
		next.y = nexty;
		next.z = nextz;
		int rr = 0;
		/*if ((lids || objects) && //(rr = m_game.m_object.GetClosestMonsterObject(l, objects, pos, &endpos, &next, 10000, &monster, excludes)))
			m_game.GetSafeMonsterObject(lids == NULL || lids->size() == 0 ? NULL : lids, objects == NULL || objects->size() == 0 ? NULL : objects, excludes, m_game.m_player.GetPosition(), 60.f, &monster))
		{
			//if (rr == 1)
				m_game.Log(2, _T("quest run:found monster:%I64x %I64x on my path, its my interesting!"), monster._low, monster._high);
				rr = 1;
			//else if (rr == 2)
			//{
				//m_game.Log(2, _T("quest run:found monster:%I64x %I64x on my path, this would attack me!"), monster._low, monster._high);
				//onMypath = true;
			//}
			resultType = rr;
			result = monster;
			return false;
		}*/

		endx = end[2];
		endy = end[0];
		endz = end[1];
		if (!r && result == RUN_RESULT_INITIAL)
			result = RUN_RESULT_UNKNOWN_ERROR;
		return r;
	}
	void BetweendHearbeatCallback()
	{
	}
	bool CheckMonsters(float nextx, float nexty, float nextz)
	{
		//WoWGUID monster;
		//int targetsize = (lids ? lids->size() : 0) + (objects ? objects->size() : 0);
		//uint64 starttick = GetTickCount64();
		//if (targetsize > 0 && m_game.GetSafeMonsterObject(lids == NULL || lids->size() == 0 ? NULL : lids, objects == NULL || objects->size() == 0 ? NULL : objects, excludes, m_game.m_player.GetPosition(), 60.f, &monster))
		//{
		//	m_game.Log(2, _T("quest run:found monster:%I64x %I64x close to me, break patrol!"), monster._high, monster._low);
		//	result = monster;
		//	return true;
		//}
		//if (targetsize == 0)
		m_game.m_monsterGrid.UpdateCloseMonstersPositions();

		//check if next step is dangerous
		if (danger_check && m_game.m_monsterGrid.GetLastMonsterCloseTick() > pgnext.GetBuildTick())
		{
			uint64 grid = TargetPos::ToGrid(nextx, nexty, nextz);
			uint32 danger = 0;
			if (!_dangerZone.find(grid, NULL) && m_game.IsDangerAround(nextx, nexty, nextz, false, &danger))
			{
				m_game.Log(2, _T("quest run:next step is dangerous, quit run!"));
				_dangerZone.UpdateZoneInfo(grid, danger);
				result = RUN_RESULT_DANGER_AROUND;
				return true;
			}
		}
		//player is in combat, not need to check monsters on the path
		if (m_game.IsInCombat())
			return false;
		uint32 state = 0;
		WoWGUID monster = m_game.m_monsterGrid.GetAroundMonsters(nextx, nexty, nextz, 8, state, gathered);
		if (!monster.IsEmpty())
		{
			m_game.Log(2, _T("quest run: found monster:%I64x %I64x on my path, this would attack me, state:%d!"), monster._high, monster._low, state);
			WorldPosition upos;
			uint32 health;
			if (m_game.m_object.GetUnitPosition(monster, upos, NULL, 0, false) && m_game.m_object.GetUnitHealth(monster, health))
				m_game.Log(2, _T("monster position:%f, %f, %f, health:%d!"), upos.x, upos.y, upos.z, health);
			if (state < 3)
				onMypath = true;
			result = monster;
			return true;
		}
		return false;
	}

	CGame& m_game;
	const WorldPosition& pos;
	map<uint32, uint32>* lids;
	map<uint32, uint32>* objects;
	int nMinLevel;
	int nMaxLevel;
	map<WoWGUID, uint64>* excludes;
	int resultType = 0;
	StepPathGenerator pgnext;
	float* end;// [VERTEX_SIZE] ;
	float next[VERTEX_SIZE];
	float steerPos[VERTEX_SIZE] = { 0.f, 0.f, 0.f };
	uint64 startTick;
	std::map<WoWGUID, uint32>& gathered;

	bool danger_check = true;
	MyDangerZoneInfo& _dangerZone;
};

WoWGUID MyQuestMgr::RunTo(map<uint32, uint32>* lids, map<uint32, uint32>* objects, int nMinLevel, int nMaxLevel, map<WoWGUID, uint64>* excludes, int* resultType, float x, float y, float z, float distance, bool checkDanger, bool forcekill, MyDangerZoneInfo& danger)
{
	std::map<WoWGUID, uint32> gathered;
	WoWGUID lastResult = 0;
	float endPoint[VERTEX_SIZE];
	WoWGUID result(1);
	bool onmypath = false;
	QuestRunningCallback rpcb(result, m_game, endPoint, lids, objects, nMinLevel, nMaxLevel, excludes, danger, gathered);
	while (1)
	{
		rpcb.pgnext._type = PATHFIND_NORMAL;
		rpcb.onMypath = false;
		float xx = x; float yy = y; float zz = z;
		endPoint[0] = yy;
		endPoint[1] = zz;
		endPoint[2] = xx;
		//in the loop, its not refresh
		rpcb.startTick = GetTickCount64();
		if (rpcb.NormalCheck())
		{
			m_game.Log(2, _T("quest run to position:%f %f %f"), xx, yy, zz);
			m_game.MapUpdate(xx, yy);
			rpcb.danger_check = checkDanger;
			rpcb.onMypath = false;
			float endx, endy, endz, steerx, steery, steerz;
			rpcb.BuildPolyPath();
			if (rpcb.Callback(xx, yy, zz, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
			{
				/*if (onmypath && lastResult.IsCreature())
				{
					bool inevitable = false;
					m_game.m_cs.Lock();
					Unit* monster = (Unit *)m_game.m_object.Find(lastResult);
					if (monster)
						inevitable = rpcb.pgnext.MonsterWillAttack(3, 15, monster, m_game.GetLevel(), true);
					m_game.m_cs.Unlock();
					if (inevitable)
					{
						m_game.Log(2, _T("the monster is inevitable"));
						int attackresult = m_game.Attack(lastResult, FastLoot, true);
						onmypath = false;
						continue;
					}
				}
				onmypath = false;*/
				m_game.m_player.m_movement._runto(xx, yy, zz, endx, endy, endz, 1.f, distance, false, &rpcb, &rpcb.pgnext);
			}
			else if (rpcb.pgnext.GetPathType() & PATHFIND_NOT_USING_PATH)
			{
				float distToEndPoly;
				if (rpcb.pgnext.GetPolyByLocation(endPoint, true, &distToEndPoly, NULL) == 0)
					return RUN_RESULT_ENDPOINT_POLY_ERROR;//end point poly error
			}
		}
		if (rpcb.onMypath && !result.IsEmpty()/* && lastResult != result && m_game.m_monsterGrid.GetLastMonsterCloseTick() > rpcb.pgnext.GetBuildTick() */)
		{
			lastResult = result;
			onmypath = true;
			continue;
		}
		if (result == RUN_RESULT_DANGER_AROUND && lastResult != result && m_game.m_monsterGrid.GetLastMonsterCloseTick() > rpcb.pgnext.GetBuildTick())
		{
			lastResult = result;
			continue;
		}
		if (result == RUN_RESULT_GET_ON_MOUNT)
		{
			m_game.GetOnMount(false);
			continue;
		}
		if (result == RUN_RESULT_COMBAT)
		{
			//let normalcheck get the real result
			//if low level monster attacking, keep moving
			continue;
		}
		if (m_game.IsRooted())
		{
			result = m_game.NeedAssistAllMonsters(true);
			if (!result.IsEmpty())
				return result;
		}
		if (rpcb.attacked && m_game.IsAttackable(result))
		{
			//if (rpcb.pgnext.IsLongPath(rpcb.pos.x, rpcb.pos.y, rpcb.pos.z))
			{
				m_game.Log(2, _T("Quest Callback force attacking monster"));
				int attackresult = m_game.Attack(result, FastLoot, forcekill);
				m_game.Log(2, _T("Quest Callback attack result:%d"), attackresult);
				if (attackresult == ATTACK_RESULT_DANGEROUS)
					result = RUN_RESULT_DANGER_AROUND;
				continue;
			}
			return result;
		}

		if (result == RUN_RESULT_GET_ON_MOUNT)
		{
			m_game.GetOnMount(false);
			continue;
		}
		if (resultType)
			*resultType = rpcb.resultType;
		return result == RUN_RESULT_INITIAL ? WoWGUID(RUN_RESULT_SUCCEED) : result;
	}
}


class EscortCallback : public InnerRunningCallback
{
public:
	EscortCallback(WoWGUID& r,
		CGame& game,
		float* dst) :
		InnerRunningCallback(r),
		m_game(game), pgnext(m_game.m_cs, m_game.m_map), pos(m_game.m_player.GetPosition()), end(dst)
	{
	}
	void BuildPolyPath()
	{
		steerPos[0] = 0.f;
		steerPos[1] = 0.f;
		steerPos[2] = 0.f;
		onMypath = false;
		attacked = false;
		result = RUN_RESULT_INITIAL;
		m_game.UpdateMonstersPositions();

		next[2] = pos.x;
		next[0] = pos.y;
		next[1] = pos.z;

		if (!pgnext.GetFilter())
		{
			pgnext.CreateFilter(m_game.m_monsterGrid);
			pgnext.BuildPolyPath(next, end);
		}
		else
		{
			//we use the last time result to help it
			pgnext.BuildPolyPathReuse(next, end);

		}
		if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
		{
			m_game.Log(2, _T("escort run:run to unit: Build poly path failed: %x"), pgnext.GetPathType());
		}
	}
	bool NormalCheck()
	{
		if (m_game.m_action.IsActionEnd(CActionState::_RUN))
		{
			m_game.Log(2, _T("escort run:run action ended"));
			result = RUN_RESULT_UNKNOWN_ERROR;
			return false;
		}
		if (m_game.m_action.IsPending())
		{
			m_game.Log(2, _T("escort run:pending state, break running"));
			//result = RUN_RESULT_UNKNOWN_ERROR;
			result = RUN_RESULT_CROSSING_BORDER;
			return false;
		}
		WoWGUID attackme;
		if (check_attacked && !(attackme = m_game.GetAttackingTargetWhileAssist(20.f)).IsEmpty())
		{
			m_game.Log(2, _T("escort run:while we are running, we are under attack, break it!"));
			result = attackme;
			attacked = true;
			return false;
		}
		if (fabsf(end[1] - pos.z) < 2.f && m_game.m_player.GetDistance2d(end[2], end[0]) < 0.5f)
		{
			result = RUN_RESULT_SUCCEED;
			return false;
		}
		return true;
	}
	bool UpdateNextStep(float& x, float& y, float& z, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		float from[VERTEX_SIZE] = { pos.y, pos.z, pos.x };
		bool flyOrSwim = false;
		if (!dtVequal(end, steerPos) && !pgnext.IsSameStartEndPoint(next, end) && (pgnext.GetPathType() == PATHFIND_INCOMPLETE ? pgnext.GetPolyLength() < 20 : !pgnext.IsPositionAtEndPoly(end[2], end[0], end[1])))
		{
			pgnext.Reset();
			//float startPoint[VERTEX_SIZE];
			//dtVcopy(startPoint, next);
			//pgnext.BuildPolyPath(startPoint, end);
			m_game.UpdateMonstersPositions();
			pgnext.BuildPolyPath(next, end);
			bool atEndPoly = TRUE;
			if (pgnext.GetPathType() == PATHFIND_INCOMPLETE && pgnext.GetPolyLength() == 1 && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], &atEndPoly))
			{
				m_game.Log(2, _T("escort run to position: stack: at last step"));
				result = RUN_RESULT_PATH_ERROR;
				return false;
			}
			if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
			{
				m_game.Log(2, _T("escort run:run to unit: Build poly path failed: %x"), pgnext.GetPathType());
				result = RUN_RESULT_UNKNOWN_ERROR;
				return false;
			}
			steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
		}
		if (steerPos[0] == 0.f && steerPos[1] == 0.f && steerPos[2] == 0.f)
		{
			if (dtVequal(next, end))
			{
				y = steery = end[0];
				z = steerz = end[1];
				x = steerx = end[2];
				result = RUN_RESULT_SUCCEED;
				return true;
			}
			m_game.Log(5, _T("escort run:build point path from:%f, %f, %f to:%f, %f, %f"), next[2], next[0], next[1], end[2], end[0], end[1]);
			uint32 result2 = pgnext.BuildPointPath(next, end, steerPos);
			if (result2 == PATHFIND_NORMAL || result2 == PATHFIND_END_POINT)
			{
				if (pgnext.GetPathType() == PATHFIND_NORMAL && pgnext.GetPolyLength() == 1
					&& m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER
					&& m_game.IsSwimOrFly())
				{
					m_game.Log(5, _T("run to position:only 1 poly and we are swimming, directly use the end point"));
					dtVcopy(steerPos, end);
				}
				else
				{
					m_game.Log(5, _T("escort run to position:build point path result:%f %f %f"), steerPos[2], steerPos[0], steerPos[1]);
					if ((pgnext.GetPolyLength() < 5 || pgnext._steerRefIndex > pgnext.GetPolyLength() - 5) && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))//almost the last
					{
						//if (flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
						//	|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
						//{
						//	pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
						//	dtVcopy(steerPos, end);
						//	m_game.Log(5, _T("As we fly/swim, and we close to the dest, directly use the end point"));
						//}
					}
				}

				/*vertex_arrary tmp = Split(next, next2);
				x = tmp.value[2];
				y = tmp.value[0];
				z = tmp.value[1];*/
			}
			else
			{
				if ((flyOrSwim = (m_game.IsSwimOrFly()/* && dtVdist2D(next, end) < 0.5f && fabs(next[1] - end[1]) > 2.f*/
						|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
					&& m_game.m_map.isInLineOfSight(pos.x, pos.y, pos.z + 2.f, end[2], end[0], end[1] + 2.f))
				{
					pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, directly use the end point"));
				}
				else
				{
					m_game.Log(2, _T("escort run:build point path failed:%x"), pgnext.GetPathType());
					return false;
				}
			}
		}
		else
		{
			if (pgnext._steerRefIndex == pgnext.GetPolyLength() - 1 && !dtVequal(steerPos, end) && pgnext.IsPositionFarFromEndPoly(end[2], end[0], end[1], NULL))
			{
				if (flyOrSwim = (m_game.IsSwimOrFly()
					|| m_game.m_map.getLiquidStatus(end[2], end[0], end[1], end[1], MAP_ALL_LIQUIDS, m_game.GetHoverHeight() * m_game.m_player.GetCollisionHeight() * SWIM_SCALE, NULL) == LIQUID_MAP_UNDER_WATER))
				{
					pgnext._steerRefIndex = pgnext.GetPolyLength() - 1;
					dtVcopy(steerPos, end);
					m_game.Log(5, _T("As we fly/swim, and steer to the last, directly use the end point"));
				}
			}
		}
		float next2[VERTEX_SIZE];
		steery = next2[0] = steerPos[0];
		steerz = next2[1] = steerPos[1];
		steerx = next2[2] = steerPos[2];
		pgnext.SplitPath(next, next2, heartbeat > 4.f ? 4.f : heartbeat, m_game.IsSwimOrFly() || flyOrSwim);

		if (steerPos[0] == next2[0] && steerPos[2] == next2[2])
			steerPos[0] = steerPos[1] = steerPos[2] = 0.f;
		x = next2[2];
		y = next2[0];
		z = next2[1];
		dtVcopy(next, next2);
		return true;
	}
	bool IsInterrupted(bool& stopAtLast)
	{
		if (!NormalCheck())
		{
			if (result == RUN_RESULT_INITIAL)
				result = RUN_RESULT_UNKNOWN_ERROR;
			return true;
		}
		return FALSE;
	}
	void Interrupted(uint32 reason)
	{
		if (reason == SMSG_QUEST_UPDATE_ADD_CREDIT)
			result = RUN_RESULT_QUEST_OBJECTIVE_UPDATED;
		else if (reason == SMSG_CONNECT_TO || reason == SMSG_NEW_WORLD)
			result = RUN_RESULT_CROSSING_BORDER;
		else
			result = RUN_RESULT_UNKNOWN_ERROR;
	}
	bool Callback(float& nextx, float& nexty, float& nextz, float& endx, float& endy, float& endz, float& steerx, float& steery, float& steerz, float heartbeat)
	{
		if (pgnext.GetPathType() != PATHFIND_NORMAL && pgnext.GetPathType() != PATHFIND_INCOMPLETE)
		{
			result = RUN_RESULT_UNKNOWN_ERROR;
			return false;
		}
		bool r = UpdateNextStep(nextx, nexty, nextz, steerx, steery, steerz, heartbeat);
		WorldPosition endpos;
		endpos.x = end[2];
		endpos.y = end[0];
		endpos.z = end[1];
		WorldPosition next;
		next.x = nextx;
		next.y = nexty;
		next.z = nextz;
		int rr = 0;

		endx = end[2];
		endy = end[0];
		endz = end[1];
		if (!r && result == RUN_RESULT_INITIAL)
			result = RUN_RESULT_UNKNOWN_ERROR;
		return r;
	}
	void BetweendHearbeatCallback()
	{
	}
	bool CheckMonsters(float nextx, float nexty, float nextz)
	{
		return false;
	}

	CGame& m_game;
	const WorldPosition& pos;
	StepPathGenerator pgnext;
	bool check_attacked = true;
	float* end;// [VERTEX_SIZE] ;
	float next[VERTEX_SIZE];
	float steerPos[VERTEX_SIZE] = { 0.f, 0.f, 0.f };
};
void MyQuestMgr::Escort(uint32 questId, uint32 entry)
{
	if (!entry)
	{
		QuestInfo& questinfo = QuestDataStore::instance.quests[questId];
		ASSERT(questinfo.source->type == 1);
		entry = questinfo.source->entry;
	}
	uint64 now = GetTickCount64();
	WoWGUID npc;
	do {
		npc = m_game.m_object.GetUnitByEntry(entry);
		if (npc.IsEmpty())
			Sleep(20);
		else
			break;
	} while (GetTickCount64() - now < 5000);
	if (npc.IsEmpty())
	{
		m_game.Log(2, _T("Not get the escort npc:%d"), entry);
		return;
	}

	m_game.m_player.m_assistingNpc = npc;
	m_game.m_lfg.m_role = PLAYER_ROLE_TANK;
	_Escort(questId, npc);
	m_game.m_player.m_assistingNpc = 0;
	m_game.m_lfg.m_role = PLAYER_ROLE_NONE;

}
void MyQuestMgr::_Escort(uint32 questId, WoWGUID& npc)
{
	while (1)
	{
		if (m_game.IsGameEnd() || m_game.IsDead())
			return;
		QuestStatus status = GetQuestStatus(questId);
		if (status != QuestStatus::IN_PROGRESS)
			return;

		WoWGUID attackme = m_game.GetAttackingTargetWhileAssist(20.f);
		if (!attackme.IsEmpty())
			m_game.Attack(attackme, NULL, true);
		//if attack failed, run to npc
		{
			WorldPosition upos;
			float bossize;
			if (!m_game.m_object.GetUnitPosition(npc, upos, &bossize, 0, false))
			{
				m_game.Log(2, _T("Escort npc position error!"));
				return;
			}

			float d = m_game.m_player.m_player->GetDistance2d(upos.x, upos.y);
			if (d > 10.f)
			{
				WoWGUID result = npc;
				float endPoint[VERTEX_SIZE] = { upos.y, upos.z, upos.x };
				EscortCallback escb(result, m_game, endPoint);
				escb.pgnext._type = PATHFIND_NORMAL;
				escb.check_attacked = d < 20.f;
				if (escb.NormalCheck())
				{
					m_game.MapUpdate(upos.x, upos.y);
					escb.BuildPolyPath();
					float xx = upos.x; float yy = upos.y; float zz = upos.z;
					float endx, endy, endz, steerx, steery, steerz;
					if (escb.Callback(xx, yy, zz, endx, endy, endz, steerx, steery, steerz, SMOOTH_PATH_STEP_SIZE))
						m_game.m_player.m_movement._runto(xx, yy, zz, endx, endy, endz, 1.f, 2.f, false, &escb, &escb.pgnext);
					else if (escb.pgnext.GetPathType() & PATHFIND_NOT_USING_PATH)
					{
						Sleep(200);
						continue;
					}
				}
				if (result != RUN_RESULT_SUCCEED)
					Sleep(20);
			}
			else
				Sleep(100);
		}

	}
}
