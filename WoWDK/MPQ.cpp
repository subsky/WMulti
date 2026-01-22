#include "MPQ.h"
#include "MPQ/StormLib.h"
#include "MPQ/CascLib.h"


// MPQ file to be opened
CMPQ::CMPQ() : m_storage(NULL)
{
	InitializeCriticalSection(&m_cs);
}
CMPQ::~CMPQ()
{
	Close();
}
bool CMPQ::Open(LPCTSTR fn)
{
    //CascOpenStorage("/mnt/wow/Data:wow", 0, &storage);
    CASC_OPEN_STORAGE_ARGS args = {};
    args.Size = sizeof(CASC_OPEN_STORAGE_ARGS);
    args.szLocalPath = fn;
#ifdef ERA
    args.szCodeName = _T("wow_classic_era");
#elif defined WLK
    args.szCodeName = _T("wow_classic");
#endif
    args.dwLocaleMask = CASC_LOCALE_ENUS;

    return CascOpenStorageEx(nullptr, &args, false, &m_storage);
}
bool CMPQ::SOpenPatchArchive(LPCTSTR*filename)
{
	//const char *base = strstr(filename, "base");
	//return SFileOpenPatchArchive(m_mpq, filename, base == NULL ? "base" : NULL, MPQ_OPEN_READ_ONLY);
	return false;
}
void CMPQ::EnumFiles()
{
	HANDLE hFind;
	CASC_FIND_DATA FindData;
	hFind = CascFindFirstFile(m_storage, "*", &FindData, NULL);
	bool bFileFound = true;
	if (hFind != NULL)
	{
		while (bFileFound)
		{
			bFileFound = CascFindNextFile(hFind, &FindData);
		}

		CascFindNextFile(hFind, &FindData);
	}
}
struct DB2FileInfo
{
    uint32 FileDataId;
    LPCTSTR Name;
};

DB2FileInfo const DBFilesClientList[] =
{
    { 1260179, _T("Achievement.db2") },
    { 1324299, _T("Achievement_Category.db2") },
    { 1115949, _T("AdventureJournal.db2") },
    { 1267070, _T("AdventureMapPOI.db2") },
    { 1710672, _T("AlliedRace.db2") },
    { 1720145, _T("AlliedRaceRacialAbility.db2") },
    { 1304323, _T("AnimKit.db2") },
    { 1375433, _T("AnimKitBoneSet.db2") },
    { 1266937, _T("AnimKitBoneSetAlias.db2") },
    { 1300872, _T("AnimKitConfig.db2") },
    { 1300873, _T("AnimKitConfigBoneSet.db2") },
    { 1266540, _T("AnimKitPriority.db2") },
    { 1559807, _T("AnimKitReplacement.db2") },
    { 1304324, _T("AnimKitSegment.db2") },
    { 1301100, _T("AnimReplacement.db2") },
    { 1284817, _T("AnimReplacementSet.db2") },
    { 1375431, _T("AnimationData.db2") },
    { 2123730, _T("AreaConditionalData.db2") },
    { 1537162, _T("AreaFarClipOverride.db2") },
    { 1093406, _T("AreaGroupMember.db2") },
    { 1000630, _T("AreaPOI.db2") },
    { 1000631, _T("AreaPOIState.db2") },
    { 1353545, _T("AreaTable.db2") },
    { 1354401, _T("AreaTrigger.db2") },
    { 1352378, _T("AreaTriggerActionSet.db2") },
    { 1332554, _T("AreaTriggerBox.db2") },
    { 1937227, _T("AreaTriggerCreateProperties.db2") },
    { 1121943, _T("AreaTriggerCylinder.db2") },
    { 1315630, _T("AreaTriggerSphere.db2") },
    { 1284818, _T("ArmorLocation.db2") },
    { 1007934, _T("Artifact.db2") },
    { 1116407, _T("ArtifactAppearance.db2") },
    { 1116408, _T("ArtifactAppearanceSet.db2") },
    { 1376210, _T("ArtifactCategory.db2") },
    { 2029780, _T("ArtifactItemToTransmog.db2") },
    { 1007937, _T("ArtifactPower.db2") },
    { 1133731, _T("ArtifactPowerLink.db2") },
    { 1597467, _T("ArtifactPowerPicker.db2") },
    { 1261405, _T("ArtifactPowerRank.db2") },
    { 1036203, _T("ArtifactQuestXP.db2") },
    { 1600114, _T("ArtifactTier.db2") },
    { 1094540, _T("ArtifactUnlock.db2") },
    { 1237439, _T("AuctionHouse.db2") },
    { 1846046, _T("AzeriteEmpoweredItem.db2") },
    { 2829665, _T("AzeriteEssence.db2") },
    { 2829666, _T("AzeriteEssencePower.db2") },
    { 1846048, _T("AzeriteItem.db2") },
    { 1915395, _T("AzeriteItemMilestonePower.db2") },
    { 3148050, _T("AzeriteKnowledgeMultiplier.db2") },
    { 3147968, _T("AzeriteLevelInfo.db2") },
    { 1846044, _T("AzeritePower.db2") },
    { 1846040, _T("AzeritePowerSetMember.db2") },
    { 1846043, _T("AzeriteTierUnlock.db2") },
    { 2446322, _T("AzeriteTierUnlockSet.db2") },
    { 2564314, _T("AzeriteUnlockMapping.db2") },
    { 1284819, _T("BankBagSlotPrices.db2") },
    { 1373459, _T("BannedAddons.db2") },
    { 1237437, _T("BarberShopStyle.db2") },
    { 2499852, _T("BarrageEffect.db2") },
    { 841610, _T("BattlePetAbility.db2") },
    { 801575, _T("BattlePetAbilityEffect.db2") },
    { 801576, _T("BattlePetAbilityState.db2") },
    { 801577, _T("BattlePetAbilityTurn.db2") },
    { 801578, _T("BattlePetBreedQuality.db2") },
    { 801579, _T("BattlePetBreedState.db2") },
    { 1802988, _T("BattlePetDisplayOverride.db2") },
    { 801580, _T("BattlePetEffectProperties.db2") },
    { 841648, _T("BattlePetNPCTeamMember.db2") },
    { 841622, _T("BattlePetSpecies.db2") },
    { 801581, _T("BattlePetSpeciesState.db2") },
    { 801582, _T("BattlePetSpeciesXAbility.db2") },
    { 801583, _T("BattlePetState.db2") },
    { 801584, _T("BattlePetVisual.db2") },
    { 1360265, _T("BattlemasterList.db2") },
    { 1525607, _T("BeamEffect.db2") },
    { 1467254, _T("BoneWindModifierModel.db2") },
    { 1416756, _T("BoneWindModifiers.db2") },
    { 1983274, _T("BonusRoll.db2") },
    { 1367866, _T("Bounty.db2") },
    { 1367865, _T("BountySet.db2") },
    { 841604, _T("BroadcastText.db2") },
    { 2166900, _T("BroadcastTextDuration.db2") },
    { 1117695, _T("CameraEffect.db2") },
    { 1117696, _T("CameraEffectEntry.db2") },
    { 1343308, _T("CameraMode.db2") },
    { 2031607, _T("Campaign.db2") },
    { 2031611, _T("CampaignXCondition.db2") },
    { 2036722, _T("CampaignXQuestLine.db2") },
    { 1283018, _T("CastableRaidBuffs.db2") },
    { 1592470, _T("CelestialBody.db2") },
    { 1068162, _T("Cfg_Categories.db2") },
    { 1080949, _T("Cfg_Configs.db2") },
    { 1082876, _T("Cfg_Regions.db2") },
    { 2965645, _T("ChallengeModeItemBonusOverride.db2") },
    { 1343386, _T("CharBaseInfo.db2") },
    { 1375798, _T("CharBaseSection.db2") },
    { 1360262, _T("CharComponentTextureLayouts.db2") },
    { 1360263, _T("CharComponentTextureSections.db2") },
    { 1256914, _T("CharHairGeosets.db2") },
    { 2388725, _T("CharSectionCondition.db2") },
    { 1365366, _T("CharSections.db2") },
    { 972425, _T("CharShipment.db2") },
    { 972405, _T("CharShipmentContainer.db2") },
    { 1237591, _T("CharStartOutfit.db2") },
    { 1349054, _T("CharTitles.db2") },
    { 1028733, _T("CharacterFaceBoneSet.db2") },
    { 1369752, _T("CharacterFacialHairStyles.db2") },
    { 1344281, _T("CharacterLoadout.db2") },
    { 1302846, _T("CharacterLoadoutItem.db2") },
    { 1815417, _T("CharacterServiceInfo.db2") },
    { 1345278, _T("ChatChannels.db2") },
    { 1117084, _T("ChatProfanity.db2") },
    { 1306188, _T("ChrClassRaceSex.db2") },
    { 1267497, _T("ChrClassTitle.db2") },
    { 1316515, _T("ChrClassUIDisplay.db2") },
    { 1267498, _T("ChrClassVillain.db2") },
    { 1361031, _T("ChrClasses.db2") },
    { 1121420, _T("ChrClassesXPowerTypes.db2") },
    { 1611874, _T("ChrCustomization.db2") },
    { 1305311, _T("ChrRaces.db2") },
    { 1343390, _T("ChrSpecialization.db2") },
    { 984529, _T("ChrUpgradeBucket.db2") },
    { 984528, _T("ChrUpgradeBucketSpell.db2") },
    { 984530, _T("ChrUpgradeTier.db2") },
    { 1294214, _T("CinematicCamera.db2") },
    { 1134583, _T("CinematicSequences.db2") },
    { 1939843, _T("ClientSceneEffect.db2") },
    { 1465903, _T("CloakDampening.db2") },
    { 2175218, _T("CloneEffect.db2") },
    { 1120958, _T("CombatCondition.db2") },
    { 3067644, _T("CommentatorIndirectSpell.db2") },
    { 1664251, _T("CommentatorStartLocation.db2") },
    { 1661584, _T("CommentatorTrackedCooldown.db2") },
    { 2098645, _T("CommunityIcon.db2") },
    { 1349053, _T("ComponentModelFileData.db2") },
    { 1278239, _T("ComponentTextureFileData.db2") },
    { 1709409, _T("ConfigurationWarning.db2") },
    { 1962930, _T("ContentTuning.db2") },
    { 2976765, _T("ContentTuningXExpected.db2") },
    { 1587153, _T("Contribution.db2") },
    { 2143633, _T("ContributionStyle.db2") },
    { 2143634, _T("ContributionStyleContainer.db2") },
    { 1260801, _T("ConversationLine.db2") },
    { 3220711, _T("CorruptionEffects.db2") },
    { 841631, _T("Creature.db2") },
    { 879282, _T("CreatureDifficulty.db2") },
    { 1146692, _T("CreatureDispXUiCamera.db2") },
    { 1108759, _T("CreatureDisplayInfo.db2") },
    { 1332686, _T("CreatureDisplayInfoCond.db2") },
    { 1586882, _T("CreatureDisplayInfoEvt.db2") },
    { 1264997, _T("CreatureDisplayInfoExtra.db2") },
    { 1720141, _T("CreatureDisplayInfoGeosetData.db2") },
    { 1146698, _T("CreatureDisplayInfoTrn.db2") },
    { 1351351, _T("CreatureFamily.db2") },
    { 1131322, _T("CreatureImmunities.db2") },
    { 1365368, _T("CreatureModelData.db2") },
    { 1125666, _T("CreatureMovementInfo.db2") },
    { 1344466, _T("CreatureSoundData.db2") },
    { 1131315, _T("CreatureType.db2") },
    { 1587158, _T("CreatureXContribution.db2") },
    { 1864302, _T("CreatureXDisplayInfo.db2") },
    { 1263817, _T("Criteria.db2") },
    { 1263818, _T("CriteriaTree.db2") },
    { 1345969, _T("CriteriaTreeXEffect.db2") },
    { 1125667, _T("CurrencyCategory.db2") },
    { 1934603, _T("CurrencyContainer.db2") },
    { 1095531, _T("CurrencyTypes.db2") },
    { 892585, _T("Curve.db2") },
    { 892586, _T("CurvePoint.db2") },
    { 1279415, _T("DeathThudLookups.db2") },
    { 1278176, _T("DecalProperties.db2") },
    { 1279100, _T("DeclinedWord.db2") },
    { 1279099, _T("DeclinedWordCases.db2") },
    { 1122116, _T("DestructibleModelData.db2") },
    { 922722, _T("DeviceBlacklist.db2") },
    { 925422, _T("DeviceDefaultSettings.db2") },
    { 1352127, _T("Difficulty.db2") },
    { 1304325, _T("DissolveEffect.db2") },
    { 922720, _T("DriverBlacklist.db2") },
    { 1347279, _T("DungeonEncounter.db2") },
    { 1283019, _T("DurabilityCosts.db2") },
    { 1130268, _T("DurabilityQuality.db2") },
    { 1387381, _T("EdgeGlowEffect.db2") },
    { 1343602, _T("Emotes.db2") },
    { 1347273, _T("EmotesText.db2") },
    { 1283024, _T("EmotesTextData.db2") },
    { 1286524, _T("EmotesTextSound.db2") },
    { 1278398, _T("EnvironmentalDamage.db2") },
    { 1343313, _T("Exhaustion.db2") },
    { 1937326, _T("ExpectedStat.db2") },
    { 1969773, _T("ExpectedStatMod.db2") },
    { 1361972, _T("Faction.db2") },
    { 1343595, _T("FactionGroup.db2") },
    { 1361579, _T("FactionTemplate.db2") },
    { 1308056, _T("FootprintTextures.db2") },
    { 1267647, _T("FootstepTerrainLookup.db2") },
    { 1237638, _T("FriendshipRepReaction.db2") },
    { 1237639, _T("FriendshipReputation.db2") },
    { 1348282, _T("FullScreenEffect.db2") },
    { 1283025, _T("GMSurveyAnswers.db2") },
    { 1278177, _T("GMSurveyCurrentSurvey.db2") },
    { 1278178, _T("GMSurveyQuestions.db2") },
    { 1283020, _T("GMSurveySurveys.db2") },
    { 2922072, _T("GameClockDebug.db2") },
    { 1266737, _T("GameObjectArtKit.db2") },
    { 1302847, _T("GameObjectDiffAnimMap.db2") },
    { 1266277, _T("GameObjectDisplayInfo.db2") },
    { 1345272, _T("GameObjectDisplayInfoXSoundKit.db2") },
    { 841620, _T("GameObjects.db2") },
    { 1368021, _T("GameTips.db2") },
    { 966238, _T("GarrAbility.db2") },
    { 1020248, _T("GarrAbilityCategory.db2") },
    { 966241, _T("GarrAbilityEffect.db2") },
    { 929747, _T("GarrBuilding.db2") },
    { 943937, _T("GarrBuildingDoodadSet.db2") },
    { 983298, _T("GarrBuildingPlotInst.db2") },
    { 981570, _T("GarrClassSpec.db2") },
    { 1380674, _T("GarrClassSpecPlayerCond.db2") },
    { 975304, _T("GarrEncounter.db2") },
    { 1354772, _T("GarrEncounterSetXEncounter.db2") },
    { 967961, _T("GarrEncounterXMechanic.db2") },
    { 981569, _T("GarrFollItemSetMember.db2") },
    { 1345970, _T("GarrFollSupportSpell.db2") },
    { 949906, _T("GarrFollower.db2") },
    { 970979, _T("GarrFollowerLevelXP.db2") },
    { 1027793, _T("GarrFollowerQuality.db2") },
    { 1361029, _T("GarrFollowerSetXFollower.db2") },
    { 1118784, _T("GarrFollowerType.db2") },
    { 1412636, _T("GarrFollowerUICreature.db2") },
    { 968468, _T("GarrFollowerXAbility.db2") },
    { 1572314, _T("GarrItemLevelUpgradeData.db2") },
    { 967963, _T("GarrMechanic.db2") },
    { 1391531, _T("GarrMechanicSetXMechanic.db2") },
    { 967964, _T("GarrMechanicType.db2") },
    { 967962, _T("GarrMission.db2") },
    { 1125220, _T("GarrMissionTexture.db2") },
    { 984174, _T("GarrMissionType.db2") },
    { 967960, _T("GarrMissionXEncounter.db2") },
    { 1359096, _T("GarrMissionXFollower.db2") },
    { 1138458, _T("GarrMssnBonusAbility.db2") },
    { 937634, _T("GarrPlot.db2") },
    { 929743, _T("GarrPlotBuilding.db2") },
    { 929742, _T("GarrPlotInstance.db2") },
    { 937635, _T("GarrPlotUICategory.db2") },
    { 939295, _T("GarrSiteLevel.db2") },
    { 940404, _T("GarrSiteLevelPlotInst.db2") },
    { 937647, _T("GarrSpecialization.db2") },
    { 1416758, _T("GarrString.db2") },
    { 3195601, _T("GarrTalTreeXGarrTalResearch.db2") },
    { 1361032, _T("GarrTalent.db2") },
    { 3069763, _T("GarrTalentRank.db2") },
    { 3195518, _T("GarrTalentResearch.db2") },
    { 1361030, _T("GarrTalentTree.db2") },
    { 1333161, _T("GarrType.db2") },
    { 976037, _T("GarrUiAnimClassInfo.db2") },
    { 976035, _T("GarrUiAnimRaceInfo.db2") },
    { 1343604, _T("GemProperties.db2") },
    { 1394440, _T("GlobalStrings.db2") },
    { 1270147, _T("GlyphBindableSpell.db2") },
    { 948546, _T("GlyphExclusiveCategory.db2") },
    { 1345274, _T("GlyphProperties.db2") },
    { 948496, _T("GlyphRequiredSpec.db2") },
    { 2433582, _T("GradientEffect.db2") },
    { 1308057, _T("GroundEffectDoodad.db2") },
    { 1308499, _T("GroundEffectTexture.db2") },
    { 974813, _T("GroupFinderActivity.db2") },
    { 974814, _T("GroupFinderActivityGrp.db2") },
    { 974812, _T("GroupFinderCategory.db2") },
    { 1286526, _T("GuildColorBackground.db2") },
    { 1286527, _T("GuildColorBorder.db2") },
    { 1286525, _T("GuildColorEmblem.db2") },
    { 2734754, _T("GuildEmblem.db2") },
    { 1135238, _T("GuildPerkSpells.db2") },
    { 2921008, _T("GuildShirtBackground.db2") },
    { 2921475, _T("GuildShirtBorder.db2") },
    { 2909769, _T("GuildTabardBackground.db2") },
    { 2920485, _T("GuildTabardBorder.db2") },
    { 2910470, _T("GuildTabardEmblem.db2") },
    { 1097696, _T("Heirloom.db2") },
    { 1348283, _T("HelmetAnimScaling.db2") },
    { 2821752, _T("HelmetGeosetData.db2") },
    { 996358, _T("HighlightColor.db2") },
    { 996360, _T("HolidayDescriptions.db2") },
    { 996359, _T("HolidayNames.db2") },
    { 996357, _T("Holidays.db2") },
    { 1995523, _T("Hotfixes.db2") },
    { 1121229, _T("ImportPriceArmor.db2") },
    { 1121228, _T("ImportPriceQuality.db2") },
    { 1121227, _T("ImportPriceShield.db2") },
    { 1121230, _T("ImportPriceWeapon.db2") },
    { 1336651, _T("InvasionClientData.db2") },
    { 841626, _T("Item.db2") },
    { 982462, _T("ItemAppearance.db2") },
    { 1248126, _T("ItemAppearanceXUiCamera.db2") },
    { 1283021, _T("ItemArmorQuality.db2") },
    { 1277741, _T("ItemArmorShield.db2") },
    { 1283022, _T("ItemArmorTotal.db2") },
    { 1278179, _T("ItemBagFamily.db2") },
    { 959070, _T("ItemBonus.db2") },
    { 1805807, _T("ItemBonusList.db2") },
    { 3025306, _T("ItemBonusListGroupEntry.db2") },
    { 1320358, _T("ItemBonusListLevelDelta.db2") },
    { 2924997, _T("ItemBonusListWarforgeLevelDelta.db2") },
    { 3026822, _T("ItemBonusSequenceSpell.db2") },
    { 987134, _T("ItemBonusTreeNode.db2") },
    { 1247926, _T("ItemChildEquipment.db2") },
    { 1140189, _T("ItemClass.db2") },
    { 1405665, _T("ItemContextPickerEntry.db2") },
    { 801670, _T("ItemCurrencyCost.db2") },
    { 1277740, _T("ItemDamageAmmo.db2") },
    { 1277743, _T("ItemDamageOneHand.db2") },
    { 1277739, _T("ItemDamageOneHandCaster.db2") },
    { 1277738, _T("ItemDamageTwoHand.db2") },
    { 1277742, _T("ItemDamageTwoHandCaster.db2") },
    { 1134087, _T("ItemDisenchantLoot.db2") },
    { 1266429, _T("ItemDisplayInfo.db2") },
    { 1280614, _T("ItemDisplayInfoMaterialRes.db2") },
    { 1146690, _T("ItemDisplayXUiCamera.db2") },
    { 969941, _T("ItemEffect.db2") },
    { 801681, _T("ItemExtendedCost.db2") },
    { 2358574, _T("ItemFallbackVisual.db2") },
    { 1283023, _T("ItemGroupSounds.db2") },
    { 1588911, _T("ItemLevelSelector.db2") },
    { 1624937, _T("ItemLevelSelectorQuality.db2") },
    { 1624933, _T("ItemLevelSelectorQualitySet.db2") },
    { 1237440, _T("ItemLimitCategory.db2") },
    { 1378590, _T("ItemLimitCategoryCondition.db2") },
    { 982457, _T("ItemModifiedAppearance.db2") },
    { 1278399, _T("ItemModifiedAppearanceExtra.db2") },
    { 1332559, _T("ItemNameDescription.db2") },
    { 1302240, _T("ItemPetFood.db2") },
    { 1121231, _T("ItemPriceBase.db2") },
    { 1237441, _T("ItemRandomProperties.db2") },
    { 1237592, _T("ItemRandomSuffix.db2") },
    { 1270315, _T("ItemRangedDisplayInfo.db2") },
    { 1273408, _T("ItemSearchName.db2") },
    { 1343609, _T("ItemSet.db2") },
    { 1314689, _T("ItemSetSpell.db2") },
    { 1572924, _T("ItemSparse.db2") },
    { 1135120, _T("ItemSpec.db2") },
    { 1134576, _T("ItemSpecOverride.db2") },
    { 1261604, _T("ItemSubClass.db2") },
    { 1302852, _T("ItemSubClassMask.db2") },
    { 1343605, _T("ItemVisuals.db2") },
    { 3043873, _T("ItemVisualsXEffect.db2") },
    { 987133, _T("ItemXBonusTree.db2") },
    { 1240336, _T("JournalEncounter.db2") },
    { 1301155, _T("JournalEncounterCreature.db2") },
    { 1344467, _T("JournalEncounterItem.db2") },
    { 1134413, _T("JournalEncounterSection.db2") },
    { 1121901, _T("JournalEncounterXDifficulty.db2") },
    { 1722928, _T("JournalEncounterXMapLoc.db2") },
    { 1237438, _T("JournalInstance.db2") },
    { 1277744, _T("JournalItemXDifficulty.db2") },
    { 1121900, _T("JournalSectionXDifficulty.db2") },
    { 1349056, _T("JournalTier.db2") },
    { 1285009, _T("JournalTierXInstance.db2") },
    { 801693, _T("Keychain.db2") },
    { 1344761, _T("KeystoneAffix.db2") },
    { 1343606, _T("LFGDungeonExpansion.db2") },
    { 1135058, _T("LFGDungeonGroup.db2") },
    { 1361033, _T("LFGDungeons.db2") },
    { 982805, _T("LFGRoleRequirement.db2") },
    { 984702, _T("LanguageWords.db2") },
    { 1135325, _T("Languages.db2") },
    { 1339818, _T("LfgDungeonsGroupingMap.db2") },
    { 1375579, _T("Light.db2") },
    { 1375580, _T("LightData.db2") },
    { 1334669, _T("LightParams.db2") },
    { 1308501, _T("LightSkybox.db2") },
    { 2003383, _T("Lightning.db2") },
    { 1132538, _T("LiquidMaterial.db2") },
    { 1308058, _T("LiquidObject.db2") },
    { 1371380, _T("LiquidType.db2") },
    { 2261065, _T("LiquidTypeXTexture.db2") },
    { 2478235, _T("LoadingScreenSkin.db2") },
    { 1302239, _T("LoadingScreenTaxiSplines.db2") },
    { 1266541, _T("LoadingScreens.db2") },
    { 801706, _T("Locale.db2") },
    { 801707, _T("Location.db2") },
    { 1343608, _T("Lock.db2") },
    { 1284823, _T("LockType.db2") },
    { 1098785, _T("LookAtController.db2") },
    { 1240344, _T("MailTemplate.db2") },
    { 1587159, _T("ManagedWorldState.db2") },
    { 1587155, _T("ManagedWorldStateBuff.db2") },
    { 1587151, _T("ManagedWorldStateInput.db2") },
    { 1375803, _T("ManifestInterfaceActionIcon.db2") },
    { 1375801, _T("ManifestInterfaceData.db2") },
    { 1375804, _T("ManifestInterfaceItemIcon.db2") },
    { 1267335, _T("ManifestInterfaceTOCData.db2") },
    { 1375802, _T("ManifestMP3.db2") },
    { 1349477, _T("Map.db2") },
    { 1597466, _T("MapCelestialBody.db2") },
    { 801709, _T("MapChallengeMode.db2") },
    { 1367868, _T("MapDifficulty.db2") },
    { 1375435, _T("MapDifficultyXCondition.db2") },
    { 1719707, _T("MapLoadingScreen.db2") },
    { 801710, _T("MarketingPromotionsXLocale.db2") },
    { 1294217, _T("Material.db2") },
    { 1347274, _T("MinorTalent.db2") },
    { 1710117, _T("MissileTargeting.db2") },
    { 1465904, _T("ModelAnimCloakDampening.db2") },
    { 1337833, _T("ModelFileData.db2") },
    { 1399953, _T("ModelRibbonQuality.db2") },
    { 1267645, _T("ModifierTree.db2") },
    { 921760, _T("Mount.db2") },
    { 1114709, _T("MountCapability.db2") },
    { 2923510, _T("MountEquipment.db2") },
    { 1114715, _T("MountTypeXCapability.db2") },
    { 1576117, _T("MountXDisplay.db2") },
    { 1332556, _T("Movie.db2") },
    { 1301154, _T("MovieFileData.db2") },
    { 1339819, _T("MovieVariation.db2") },
    { 1965592, _T("MultiStateProperties.db2") },
    { 1965589, _T("MultiTransitionProperties.db2") },
    { 2400282, _T("MythicPlusSeason.db2") },
    { 2123783, _T("MythicPlusSeasonRewardLevels.db2") },
    { 1340661, _T("NPCModelItemSlotDisplayInfo.db2") },
    { 1282621, _T("NPCSounds.db2") },
    { 1122117, _T("NameGen.db2") },
    { 1117086, _T("NamesProfanity.db2") },
    { 1117085, _T("NamesReserved.db2") },
    { 1117087, _T("NamesReservedLocale.db2") },
    { 1953326, _T("NumTalentsAtLevel.db2") },
    { 1090577, _T("ObjectEffect.db2") },
    { 1090575, _T("ObjectEffectModifier.db2") },
    { 1090578, _T("ObjectEffectPackageElem.db2") },
    { 2066958, _T("Occluder.db2") },
    { 2115224, _T("OccluderLocation.db2") },
    { 2066959, _T("OccluderNode.db2") },
    { 1279739, _T("OutlineEffect.db2") },
    { 1002186, _T("OverrideSpellData.db2") },
    { 1394275, _T("PVPBracketTypes.db2") },
    { 1339820, _T("PVPDifficulty.db2") },
    { 972287, _T("PVPItem.db2") },
    { 2992916, _T("PVPScoreboardCellInfo.db2") },
    { 2992917, _T("PVPScoreboardColumnHeader.db2") },
    { 2992918, _T("PVPScoreboardLayout.db2") },
    { 2992919, _T("PVPStat.db2") },
    { 1271600, _T("PageTextMaterial.db2") },
    { 1252503, _T("PaperDollItemFrame.db2") },
    { 1581183, _T("ParagonReputation.db2") },
    { 1284820, _T("ParticleColor.db2") },
    { 2053913, _T("ParticulateSound.db2") },
    { 801732, _T("Path.db2") },
    { 2428705, _T("PathEdge.db2") },
    { 801733, _T("PathNode.db2") },
    { 801734, _T("PathNodeProperty.db2") },
    { 801735, _T("PathProperty.db2") },
    { 1348558, _T("Phase.db2") },
    { 1267336, _T("PhaseShiftZoneSounds.db2") },
    { 987581, _T("PhaseXPhaseGroup.db2") },
    { 1045411, _T("PlayerCondition.db2") },
    { 1251523, _T("Positioner.db2") },
    { 1251506, _T("PositionerState.db2") },
    { 1251533, _T("PositionerStateEntry.db2") },
    { 1332557, _T("PowerDisplay.db2") },
    { 1266022, _T("PowerType.db2") },
    { 1275869, _T("PrestigeLevelInfo.db2") },
    { 1585723, _T("PvpBrawl.db2") },
    { 1591100, _T("PvpScalingEffect.db2") },
    { 1591098, _T("PvpScalingEffectType.db2") },
    { 2966426, _T("PvpSeason.db2") },
    { 2470695, _T("PvpSeasonRewardLevels.db2") },
    { 1302853, _T("PvpTalent.db2") },
    { 1891534, _T("PvpTalentCategory.db2") },
    { 1950197, _T("PvpTalentSlotUnlock.db2") },
    { 2066871, _T("PvpTier.db2") },
    { 1282622, _T("QuestFactionReward.db2") },
    { 1343388, _T("QuestFeedbackEffect.db2") },
    { 1120960, _T("QuestInfo.db2") },
    { 973430, _T("QuestLine.db2") },
    { 973441, _T("QuestLineXQuest.db2") },
    { 1139047, _T("QuestMoneyReward.db2") },
    { 1251960, _T("QuestObjective.db2") },
    { 1251882, _T("QuestPOIBlob.db2") },
    { 1251883, _T("QuestPOIPoint.db2") },
    { 801743, _T("QuestPackageItem.db2") },
    { 1134585, _T("QuestSort.db2") },
    { 1139443, _T("QuestV2.db2") },
    { 1028735, _T("QuestV2CliTask.db2") },
    { 1573634, _T("QuestXGroupActivity.db2") },
    { 1139378, _T("QuestXP.db2") },
    { 3081207, _T("RafActivity.db2") },
    { 1310245, _T("RandPropPoints.db2") },
    { 1716803, _T("RelicSlotTierRequirement.db2") },
    { 1671256, _T("RelicTalent.db2") },
    { 1133729, _T("ResearchBranch.db2") },
    { 1133711, _T("ResearchField.db2") },
    { 1134090, _T("ResearchProject.db2") },
    { 1134091, _T("ResearchSite.db2") },
    { 1135072, _T("Resistances.db2") },
    { 1307156, _T("RewardPack.db2") },
    { 1307153, _T("RewardPackXCurrencyType.db2") },
    { 1307155, _T("RewardPackXItem.db2") },
    { 1398908, _T("RibbonQuality.db2") },
    { 3256786, _T("RopeEffect.db2") },
    { 1712172, _T("SDReplacementModel.db2") },
    { 2056369, _T("SSAOSettings.db2") },
    { 1141728, _T("ScalingStatDistribution.db2") },
    { 1139062, _T("Scenario.db2") },
    { 1141065, _T("ScenarioEventEntry.db2") },
    { 1132761, _T("ScenarioStep.db2") },
    { 801754, _T("SceneScript.db2") },
    { 1758036, _T("SceneScriptGlobalText.db2") },
    { 801755, _T("SceneScriptPackage.db2") },
    { 801756, _T("SceneScriptPackageMember.db2") },
    { 1758037, _T("SceneScriptText.db2") },
    { 1327082, _T("ScheduledInterval.db2") },
    { 1327083, _T("ScheduledWorldState.db2") },
    { 1327084, _T("ScheduledWorldStateGroup.db2") },
    { 1388724, _T("ScheduledWorldStateXUniqCat.db2") },
    { 1302849, _T("ScreenEffect.db2") },
    { 1279416, _T("ScreenLocation.db2") },
    { 1328719, _T("SeamlessSite.db2") },
    { 1301141, _T("ServerMessages.db2") },
    { 1239844, _T("ShadowyEffect.db2") },
    { 1954391, _T("SiegeableProperties.db2") },
    { 1240935, _T("SkillLine.db2") },
    { 1266278, _T("SkillLineAbility.db2") },
    { 1240406, _T("SkillRaceClassInfo.db2") },
    { 1310628, _T("SoundAmbience.db2") },
    { 1267065, _T("SoundAmbienceFlavor.db2") },
    { 1310246, _T("SoundBus.db2") },
    { 1598732, _T("SoundBusOverride.db2") },
    { 1092317, _T("SoundEmitterPillPoints.db2") },
    { 1092316, _T("SoundEmitters.db2") },
    { 1693131, _T("SoundEnvelope.db2") },
    { 1271601, _T("SoundFilter.db2") },
    { 1267066, _T("SoundFilterElem.db2") },
    { 1237434, _T("SoundKit.db2") },
    { 1237436, _T("SoundKitAdvanced.db2") },
    { 1307289, _T("SoundKitChild.db2") },
    { 1237435, _T("SoundKitEntry.db2") },
    { 1307288, _T("SoundKitFallback.db2") },
    { 1266542, _T("SoundOverride.db2") },
    { 1279417, _T("SoundProviderPreferences.db2") },
    { 1313612, _T("SourceInfo.db2") },
    { 1117088, _T("SpamMessages.db2") },
    { 2057624, _T("SpecSetMember.db2") },
    { 1240335, _T("SpecializationSpells.db2") },
    { 2067238, _T("SpecializationSpellsDisplay.db2") },
    { 1140089, _T("Spell.db2") },
    { 1019373, _T("SpellActionBarPref.db2") },
    { 1261603, _T("SpellActivationOverlay.db2") },
    { 1139952, _T("SpellAuraOptions.db2") },
    { 981566, _T("SpellAuraRestrictions.db2") },
    { 1280615, _T("SpellAuraVisXChrSpec.db2") },
    { 1280616, _T("SpellAuraVisibility.db2") },
    { 1134089, _T("SpellCastTimes.db2") },
    { 1002166, _T("SpellCastingRequirements.db2") },
    { 1139939, _T("SpellCategories.db2") },
    { 1280619, _T("SpellCategory.db2") },
    { 1343310, _T("SpellChainEffects.db2") },
    { 979663, _T("SpellClassOptions.db2") },
    { 2428696, _T("SpellClutterAreaEffectCounts.db2") },
    { 2428707, _T("SpellClutterFrameRates.db2") },
    { 2428708, _T("SpellClutterImpactModelCounts.db2") },
    { 2428697, _T("SpellClutterKitDistances.db2") },
    { 2428733, _T("SpellClutterMissileDist.db2") },
    { 2428698, _T("SpellClutterWeaponTrailDist.db2") },
    { 1139924, _T("SpellCooldowns.db2") },
    { 1140004, _T("SpellDescriptionVariables.db2") },
    { 1137829, _T("SpellDispelType.db2") },
    { 1137828, _T("SpellDuration.db2") },
    { 1140088, _T("SpellEffect.db2") },
    { 1888495, _T("SpellEffectAutoDescription.db2") },
    { 1310248, _T("SpellEffectEmission.db2") },
    { 1140011, _T("SpellEquippedItems.db2") },
    { 1146819, _T("SpellFlyout.db2") },
    { 1134085, _T("SpellFlyoutItem.db2") },
    { 1280620, _T("SpellFocusObject.db2") },
    { 1139906, _T("SpellInterrupts.db2") },
    { 1362771, _T("SpellItemEnchantment.db2") },
    { 1121834, _T("SpellItemEnchantmentCondition.db2") },
    { 1127327, _T("SpellKeyboundOverride.db2") },
    { 1347275, _T("SpellLabel.db2") },
    { 1001907, _T("SpellLearnSpell.db2") },
    { 1140079, _T("SpellLevels.db2") },
    { 1014438, _T("SpellMechanic.db2") },
    { 1003144, _T("SpellMisc.db2") },
    { 897956, _T("SpellMissile.db2") },
    { 897955, _T("SpellMissileMotion.db2") },
    { 1990283, _T("SpellName.db2") },
    { 2618823, _T("SpellOverrideName.db2") },
    { 982806, _T("SpellPower.db2") },
    { 982804, _T("SpellPowerDifficulty.db2") },
    { 1140477, _T("SpellProceduralEffect.db2") },
    { 1133526, _T("SpellProcsPerMinute.db2") },
    { 1133525, _T("SpellProcsPerMinuteMod.db2") },
    { 1134584, _T("SpellRadius.db2") },
    { 1146820, _T("SpellRange.db2") },
    { 841946, _T("SpellReagents.db2") },
    { 1135239, _T("SpellReagentsCurrency.db2") },
    { 1139940, _T("SpellScaling.db2") },
    { 1139929, _T("SpellShapeshift.db2") },
    { 1280618, _T("SpellShapeshiftForm.db2") },
    { 1268903, _T("SpellSpecialUnitEffect.db2") },
    { 1139993, _T("SpellTargetRestrictions.db2") },
    { 1002162, _T("SpellTotems.db2") },
    { 897952, _T("SpellVisual.db2") },
    { 1140479, _T("SpellVisualAnim.db2") },
    { 1094006, _T("SpellVisualColorEffect.db2") },
    { 897948, _T("SpellVisualEffectName.db2") },
    { 1685317, _T("SpellVisualEvent.db2") },
    { 897949, _T("SpellVisualKit.db2") },
    { 897951, _T("SpellVisualKitAreaModel.db2") },
    { 1140480, _T("SpellVisualKitEffect.db2") },
    { 897953, _T("SpellVisualKitModelAttach.db2") },
    { 897954, _T("SpellVisualMissile.db2") },
    { 1724949, _T("SpellXDescriptionVariables.db2") },
    { 1101657, _T("SpellXSpellVisual.db2") },
    { 1604265, _T("StartupFiles.db2") },
    { 1375805, _T("Startup_Strings.db2") },
    { 1140758, _T("Stationery.db2") },
    { 1345276, _T("SummonProperties.db2") },
    { 1302850, _T("TactKey.db2") },
    { 1302851, _T("TactKeyLookup.db2") },
    { 1369062, _T("Talent.db2") },
    { 1068100, _T("TaxiNodes.db2") },
    { 1067802, _T("TaxiPath.db2") },
    { 1000437, _T("TaxiPathNode.db2") },
    { 1307290, _T("TerrainMaterial.db2") },
    { 1310249, _T("TerrainType.db2") },
    { 1284822, _T("TerrainTypeSounds.db2") },
    { 1328721, _T("TextureBlendSet.db2") },
    { 982459, _T("TextureFileData.db2") },
    { 1134586, _T("TotemCategory.db2") },
    { 988200, _T("Toy.db2") },
    { 1301101, _T("TradeSkillCategory.db2") },
    { 1329070, _T("TradeSkillItem.db2") },
    { 1338702, _T("TransformMatrix.db2") },
    { 2399695, _T("TransmogDefaultLevel.db2") },
    { 1589454, _T("TransmogHoliday.db2") },
    { 1376213, _T("TransmogSet.db2") },
    { 1576116, _T("TransmogSetGroup.db2") },
    { 1376212, _T("TransmogSetItem.db2") },
    { 1140686, _T("TransportAnimation.db2") },
    { 1121973, _T("TransportPhysics.db2") },
    { 1140687, _T("TransportRotation.db2") },
    { 975024, _T("Trophy.db2") },
    { 1729547, _T("UIExpansionDisplayInfo.db2") },
    { 1729546, _T("UIExpansionDisplayInfoIcon.db2") },
    { 1261406, _T("UiCamFbackTransmogChrRace.db2") },
    { 1261407, _T("UiCamFbackTransmogWeapon.db2") },
    { 1120287, _T("UiCamera.db2") },
    { 1120288, _T("UiCameraType.db2") },
    { 1989363, _T("UiCanvas.db2") },
    { 3182424, _T("UiItemInteraction.db2") },
    { 1957206, _T("UiMap.db2") },
    { 1957202, _T("UiMapArt.db2") },
    { 1957208, _T("UiMapArtStyleLayer.db2") },
    { 1957210, _T("UiMapArtTile.db2") },
    { 1957219, _T("UiMapAssignment.db2") },
    { 2006972, _T("UiMapFogOfWar.db2") },
    { 2006973, _T("UiMapFogOfWarVisualization.db2") },
    { 1957204, _T("UiMapGroupMember.db2") },
    { 2030690, _T("UiMapLink.db2") },
    { 1957217, _T("UiMapXMapArt.db2") },
    { 1548215, _T("UiModelScene.db2") },
    { 1548214, _T("UiModelSceneActor.db2") },
    { 1548216, _T("UiModelSceneActorDisplay.db2") },
    { 1548213, _T("UiModelSceneCamera.db2") },
    { 1993323, _T("UiPartyPose.db2") },
    { 897470, _T("UiTextureAtlas.db2") },
    { 1989276, _T("UiTextureAtlasElement.db2") },
    { 897532, _T("UiTextureAtlasMember.db2") },
    { 939159, _T("UiTextureKit.db2") },
    { 1983278, _T("UiWidget.db2") },
    { 1983639, _T("UiWidgetConstantSource.db2") },
    { 1983640, _T("UiWidgetDataSource.db2") },
    { 2322531, _T("UiWidgetMap.db2") },
    { 1983641, _T("UiWidgetStringSource.db2") },
    { 2740907, _T("UiWidgetVisTypeDataReq.db2") },
    { 1983276, _T("UiWidgetVisualization.db2") },
    { 1284821, _T("UnitBlood.db2") },
    { 1268904, _T("UnitBloodLevels.db2") },
    { 1120959, _T("UnitCondition.db2") },
    { 1237753, _T("UnitPowerBar.db2") },
    { 1368621, _T("Vehicle.db2") },
    { 1345447, _T("VehicleSeat.db2") },
    { 1279741, _T("VehicleUIIndSeat.db2") },
    { 1279740, _T("VehicleUIIndicator.db2") },
    { 892861, _T("Vignette.db2") },
    { 1634482, _T("VirtualAttachment.db2") },
    { 1634480, _T("VirtualAttachmentCustomization.db2") },
    { 1267067, _T("VocalUISounds.db2") },
    { 1355528, _T("WMOAreaTable.db2") },
    { 1323241, _T("WMOMinimapTexture.db2") },
    { 2565222, _T("WaterfallData.db2") },
    { 2565258, _T("WaypointEdge.db2") },
    { 2565265, _T("WaypointNode.db2") },
    { 2820850, _T("WaypointSafeLocs.db2") },
    { 879634, _T("WbAccessControlList.db2") },
    { 879591, _T("WbCertWhitelist.db2") },
    { 1267648, _T("WeaponImpactSounds.db2") },
    { 1267068, _T("WeaponSwingSounds2.db2") },
    { 982461, _T("WeaponTrail.db2") },
    { 1239843, _T("WeaponTrailModelDef.db2") },
    { 1239842, _T("WeaponTrailParam.db2") },
    { 1343311, _T("Weather.db2") },
    { 1965591, _T("WeatherXParticulate.db2") },
    { 943871, _T("WindSettings.db2") },
    { 975279, _T("WorldBossLockout.db2") },
    { 1267069, _T("WorldChunkSounds.db2") },
    { 1343312, _T("WorldEffect.db2") },
    { 1135240, _T("WorldElapsedTimer.db2") },
    { 1134579, _T("WorldMapOverlay.db2") },
    { 1957212, _T("WorldMapOverlayTile.db2") },
    { 1332558, _T("WorldStateExpression.db2") },
    { 1266941, _T("WorldStateZoneSounds.db2") },
    { 1310255, _T("World_PVP_Area.db2") },
    { 1310251, _T("ZoneIntroMusicTable.db2") },
    { 1310253, _T("ZoneLight.db2") },
    { 1310256, _T("ZoneLightPoint.db2") },
    { 1310254, _T("ZoneMusic.db2") },
    { 1797864, _T("ZoneStory.db2") },
};
HANDLE CMPQ::OpenFile(LPCTSTR fn)
{
    uint32 fileId = 0;
    for (DB2FileInfo const& db2 : DBFilesClientList)
    {
        if (_tcscmp(fn, db2.Name) == 0)
        {
            fileId = db2.FileDataId;
            break;
        }
    }
    if (fileId == 0)
        return NULL;

	HANDLE fh = NULL;
    if (!CascOpenFile(m_storage, CASC_FILE_DATA_ID(fileId), CASC_LOCALE_NONE, CASC_OPEN_BY_FILEID, &fh))
		CascOpenFile(m_storage, CASC_FILE_DATA_ID(fileId), CASC_LOCALE_ALL, CASC_OPEN_BY_FILEID, &fh);
	return fh;
}

// get size of a file within an mpq archive
ByteBuffer CMPQ::ReadFile(HANDLE fh)
{
    ByteBuffer bb;
	EnterCriticalSection(&m_cs);
    DWORD hi = 0;
    DWORD size = CascGetFileSize(fh, &hi);
    bb.resize(size);
	DWORD readed = 0;
    CascReadFile(fh, (void*)bb.contents(), size, &readed);
	LeaveCriticalSection(&m_cs);
    return bb;
}

int CMPQ::ReadFile(HANDLE fh, unsigned char *buf, int len)
{
	DWORD result = 0;
	EnterCriticalSection(&m_cs);
	CascReadFile(fh, (void*)buf, len, &result);
	LeaveCriticalSection(&m_cs);
	return (int)result;
}


uint32 CMPQ::GetFileSize(HANDLE fh)
{
    DWORD hi = 0;
    return CascGetFileSize(fh, &hi);
}

uint32 CMPQ::Seek(HANDLE fh, uint32 low, uint32 hi, uint32 method)
{
	return CascSetFilePointer(fh, low, (LONG *)&hi, method);
}

int64 CMPQ::GetPointer(HANDLE fh) const
{
    ULONGLONG position;
    if (!::CascSetFilePointer64(fh, 0, &position, FILE_CURRENT))
        return -1;

    return int64(position);
}

void CMPQ::Close(HANDLE fh)
{
	CascCloseFile(fh);
}

void CMPQ::Close(void)
{
	if(m_storage)
	{
	//	SFileCloseArchive(m_mpq);
		CascCloseStorage(m_storage);
		m_storage = NULL;
	}
}

///////////////////////////////////////////////////////////
///
///////////////////////////////////////////////////////////
Old_CMPQ Old_CMPQ::g_map(_T("map.mpq"));
Old_CMPQ::Old_CMPQ(LPCTSTR fn)
{
    m_storage = NULL;
    SFileOpenArchive(fn,0,STREAM_FLAG_WRITE_SHARE | STREAM_FLAG_READ_ONLY, &m_storage);
}

Old_CMPQ::~Old_CMPQ()
{
	Close();
}
bool Old_CMPQ::SOpenPatchArchive(LPCTSTR filename)
{
	LPCTSTR base = _tcsstr(filename, _T("base"));
	return SFileOpenPatchArchive(m_storage, filename, base == NULL ? "base" : NULL, MPQ_OPEN_READ_ONLY);
}

HANDLE Old_CMPQ::OpenFile(LPCTSTR fn)
{
	HANDLE fh = NULL;
#ifdef UNICODE
    CHAR data[0x100] = { 0 };
    WideCharToMultiByte(CP_UTF8, 0, fn, -1, data, sizeof(data) - 1, NULL, NULL);
    SFileOpenFileEx(m_storage, data, 0, &fh);
#else
    SFileOpenFileEx(m_storage, fn, 0, &fh);
#endif
	return fh;
}

// get size of a file within an mpq archive
ByteBuffer Old_CMPQ::ReadFile(HANDLE fh)
{
    ByteBuffer bb;
	EnterCriticalSection(&m_cs);
	uint32 size = SFileGetFileSize(fh, NULL);
    bb.resize(size);
    SFileReadFile(fh, (void*)bb.contents(), size, NULL, NULL);
	LeaveCriticalSection(&m_cs);
	return bb;
}

int Old_CMPQ::ReadFile(HANDLE fh, unsigned char *buf, int len)
{
	DWORD result = 0;
	EnterCriticalSection(&m_cs);
	SFileReadFile(fh, buf, len, &result, NULL);
	LeaveCriticalSection(&m_cs);
	return (int)result;
}

uint32 Old_CMPQ::GetFileSize(HANDLE fh)
{
    return SFileGetFileSize(fh, NULL);
}

uint32 Old_CMPQ::Seek(HANDLE fh, uint32 low, uint32 hi, uint32 method)
{
    return SFileSetFilePointer(fh, low, (LONG*)&hi, method);

}

void Old_CMPQ::Close(HANDLE fh)
{
	SFileCloseFile(fh);
}

void Old_CMPQ::Close(void)
{
	if(m_storage)
	{
		SFileCloseArchive(m_storage);
		m_storage = NULL;
	}
}

///////////////////////////////////////////////////////////
///
///////////////////////////////////////////////////////////
CMPQHelper::~CMPQHelper()
{
	/*
    for(list<CMPQ*>::iterator it = m_files.begin(); it != m_files.end(); it++)
    {
        //(*it)->Close();
        delete *it;
    }*/
}
#define MAX_PATCH_NUMBER 9

static int const patchRev[] = {16016, 16048, 16057}; 
#define PATCH_REV_COUNT 3 
#define CLIENT_BUILD 16057
#define MAX_EXPANSION 4

static const char* const langs[] = {"enGB", "enUS", "deDE", "esES", "frFR", "koKR", "zhCN", "zhTW", "enCN", "enTW", "esMX", "ruRU" };
#define LANG_COUNT 12

bool systemFileExists( const char* FileName )
{
    FILE *fp = fopen(FileName,"r");
    if( fp ) 
    {
        fclose(fp);
        return true;
    } 
    return false;
}
void GetMPQFileName(char* filename, int rev, const char* input_path, const char* locale = NULL )
{
    
    if(rev >= 13914)
    {
        if(locale != NULL)
            sprintf(filename, "%s/Data/%s/wow-update-%s-%i.MPQ", input_path, locale, locale, rev);
        else
            sprintf(filename, "%s/Data/wow-update-base-%i.MPQ", input_path, rev);
        
        return;
    }


    sprintf(filename, "%s/Data/wow-update-%i.MPQ", input_path, rev);
}


void CMPQHelper::Open(LPCTSTR path, LPCTSTR locale)
{
	TCHAR dir[256];
	_stprintf(dir, _T("%s/Data"), path);
	m_mpq.Open(dir);
    // TO : m_mpq(path)h files are needed and which are not + recheck for correct ordering
    /*
	string dir = path;
	dir += "/Data/";
    string ext = ".MPQ";
    string ldir = dir + locale + "/";

	//list<string> patches;

	char filename[512];
	sprintf(filename, "%s/Data/%s/locale-%s.MPQ", path, locale, locale);
	if (systemFileExists(filename))
	{			
		//patches.push_back(filename);
		CMPQ *pMpq =  new CMPQ(filename);
        m_files.push_back(pMpq);

		//Open MPQs
		for(int i = 0; i < PATCH_REV_COUNT; ++i)
		{
			GetMPQFileName(filename, patchRev[i], path, locale);  
			if (systemFileExists(filename))
				pMpq->SOpenPatchArchive(filename);
		}
		for (int i = 0; i < MAX_EXPANSION; i ++)
		{
			sprintf(filename, "%s/Data/%s/expansion%u-locale-%s.MPQ", path, locale, i + 1, locale);
			CMPQ *pMpq =  new CMPQ(filename);
		    m_files.push_back(pMpq);
			for(int i = 0; i < PATCH_REV_COUNT; ++i)
			{
				GetMPQFileName(filename, patchRev[i], path);    
				if (systemFileExists(filename))
					pMpq->SOpenPatchArchive(filename);
			}
		}
	}
	
	sprintf(filename,"%s/Data/world.MPQ", path);
	CMPQ *pMpq =  new CMPQ(filename);
    m_files.push_back(pMpq);
	sprintf(filename,"%s/Data/misc.MPQ", path);
	pMpq =  new CMPQ(filename);
    m_files.push_back(pMpq);
	for(int i = 0; i < PATCH_REV_COUNT; ++i)
	{
		GetMPQFileName(filename, patchRev[i], path);    
		if (systemFileExists(filename))
			pMpq->SOpenPatchArchive(filename);
	}
	for (int i = 0; i < MAX_EXPANSION; i ++)
	{
		sprintf(filename, "%s/Data/expansion%u.MPQ", path, i + 1);
		CMPQ *pMpq =  new CMPQ(filename);
		m_files.push_back(pMpq);
		for(int i = 0; i < PATCH_REV_COUNT; ++i)
		{
			GetMPQFileName(filename, patchRev[i], path);    
			if (systemFileExists(filename))
				pMpq->SOpenPatchArchive(filename);
		}
	}
 */
}
void CMPQHelper::EnumFiles()
{
	m_mpq.EnumFiles();
}

ByteBuffer CMPQHelper::ExtractFile(LPCTSTR fn)
{
    ByteBuffer bb;
    /*for(list<CMPQ*>::iterator i = m_files.begin(); i != m_files.end(); i++)
    {
        CMPQ *mpq = *i;
		HANDLE fh = NULL;
        if(mpq->IsOpen() && (fh = mpq->OpenFile(fn)) != NULL && mpq->GetFileSize(fh) > 0)
        {
           // printf("MPQE: Using %s from %s\n",fn,i->c_str());
            bb = mpq->ReadFile(fh);
			mpq->Close(fh);
            return bb;
        }
		if (fh)
			mpq->Close(fh);
    }*/
	HANDLE fh = m_mpq.OpenFile(fn);
	if (fh)
		bb = m_mpq.ReadFile(fh);
    return bb; // will be empty if returned here
}

CMPQ *CMPQHelper::FileExists(LPCTSTR fn, HANDLE &fh)
{
	/*
    for(list<CMPQ*>::iterator i = m_files.begin(); i != m_files.end(); i++)
    {
        if((*i)->IsOpen() && (fh = (*i)->OpenFile(fn)) != NULL)
		{
            return *i;
		}
    }*/
	fh = m_mpq.OpenFile(fn);
	return fh ? &m_mpq : NULL;
}
