// Each list contains sorted return addresses relative to the GOG 1.0.2 image base.

constexpr uintptr_t labels[] = {
    0x0E18D2, // CGuiInGame::DoQuickLoad
    0x11627F, 0x1162A3, 0x1162C4, 0x1162E5, 0x1163EA, 0x11640E, // CSWGuiCharButton::UpdateToolTipText
    0x11642F, // CSWGuiCharButton::UpdateToolTipText
    0x119726, // CSWGuiMainInterface::Constructor
    0x12D4D8, 0x12D4EB, // CSWGuiMessageBox::ResetButtonMessage
    0x13CA49, // CSWGuiMainMenu::OnPanelAdded
    0x14D232, // CSWGuiTutorial::ShowHelp
    0x14D2D3, // CSWGuiTutorial::ShowMultipleHelp
    0x14DD3C, 0x14DD69, // CSWGuiWagerPopup::Constructor
    0x150FEF, // CSWGuiPazaakStart::UpdateHelpText
    0x164119, // CSWGuiInGameMap::SetMapNote
    0x16896A, // CSWGuiOptionsMain::SetDescription
    0x1691BE, 0x169206, 0x16924E, 0x169296, 0x1692DE, 0x169326, // CSWGuiOptionsFeedback::PopulateOptionsListbox
    0x16936E, 0x1693B3, // CSWGuiOptionsFeedback::PopulateOptionsListbox
    0x169D6A, // CSWGuiOptionsFeedback::SetDescription
    0x16B823, // CSWGuiOptionsGraphics::SetDescription
    0x16D588, 0x16D59D, 0x16D5B2, 0x16D5C7, 0x16D5DC, // CSWGuiOptionsGraphicsAdvanced::SetAntiAliasText
    0x16D8C8, 0x16D8DD, 0x16D8F2, 0x16D907, 0x16D91C, // CSWGuiOptionsGraphicsAdvanced::SetAnisotropyText
    0x17030A, // CSWGuiOptionsSound::SetDescription
    0x17152A, 0x17153F, 0x171554, 0x171569, // CSWGuiOptionsSoundAdvanced::SetEAXText
    0x17177A, // CSWGuiOptionsSoundAdvanced::SetDescription
    0x1729CA, // CSWGuiOptionsMouse::SetDescription
    0x18CF79, // CSWGuiPartySelection::OnEnter
    0x18D59C, // CSWGuiPartySelection::UpdateCount
    0x18E390, 0x18E3A3, 0x18E3B8, 0x18E3CB, // CSWGuiPartySelection::SetAddRemoveLabel
    0x18FF2A, // CSWGuiInGameOptions::SetDescription
    0x190C11, 0x190C3E, 0x190D1C, 0x190D4B, // CSWGuiInGameJournal::Constructor
    0x191381, 0x1913B5, // CSWGuiInGameJournal::HandleInputEvent
    0x193AE3, 0x193AF9, 0x193B0F, 0x193ECB, 0x193EE1, // CSWGuiInGameAbilities::UpdateView
    0x1949AE, 0x194A2D, 0x194A9B, 0x194C48, // CSWGuiInGameAbilities::OnEnterPower
    0x198EA6, 0x198FA4, // CSWGuiInGameCharacter::SetStats
    0x19983E, // CSWGuiInGameCharacter::StartAutoLevelup
    0x19AE32, // CSWGuiInGameInventory::Constructor
    0x1A69BB, 0x1A69D1, 0x1A69E7, // CSWGuiContainer::SetContainer
    0x1A6E88, 0x1A6E9E, 0x1A6EB4, // CSWGuiContainer::SetupGiveMode
    0x1AAFEA, 0x1AB077, 0x1AB162, 0x1AB1DF, // CSWGuiStore::OnControlEntered
    0x1ABD26, 0x1ABD39, 0x1ABD65, 0x1ABD78, 0x1ABD8B, 0x1ABD9E, // CSWGuiStore::ShowSellGUI
    0x1ABE56, 0x1ABE69, 0x1ABE95, 0x1ABEA8, 0x1ABEBB, 0x1ABECE, // CSWGuiStore::ShowBuyGUI
    0x1AE100, 0x1AE1C1, // CSWGuiInGamePause::OnPanelAdded
    0x1B3515, // CSWGuiExamine::Constructor
    0x1BEA1B, 0x1BECDB, // CSWGuiUpgrade::OnEnterSlot
    0x1C31D2, 0x1C31E7, // CSWGuiCreateItem::OnPanelAdded
    0x1C5BB9, 0x1C5E11, // CSWGuiCreateItem::OnControlXButton
    0x1C6A37, 0x1C6B27, 0x1C6B3A, 0x1C6B94, 0x1C6BA7, 0x1C6BBA, // CSWGuiCreateItem::ShowSellGUI
    0x1C6BCD, // CSWGuiCreateItem::ShowSellGUI
    0x1C6D0E, 0x1C6DFF, 0x1C6E12, 0x1C6E72, 0x1C6E85, 0x1C6E98, // CSWGuiCreateItem::ShowBuyGUI
    0x1C6EAB, // CSWGuiCreateItem::ShowBuyGUI
    0x1CA8D0, 0x1CAA69, // CSWGuiCreateMedicalItem::OnControlEntered
    0x1CB5B3, 0x1CB634, 0x1CB647, 0x1CB65A, 0x1CB6FC, 0x1CB70F, // CSWGuiCreateMedicalItem::ShowSellGUI
    0x1CB722, // CSWGuiCreateMedicalItem::ShowSellGUI
    0x1CB80A, 0x1CB81D, 0x1CB87A, 0x1CB88D, 0x1CB938, 0x1CB94B, // CSWGuiCreateMedicalItem::ShowBuyGUI
    0x1CB95E, // CSWGuiCreateMedicalItem::ShowBuyGUI
    0x1CEBA8, 0x1CEBBD, 0x1CEC13, 0x1CEC74, 0x1CECA2, // CSWGuiSwoopUpgrade::OnEnterSlot
    0x1CED0E, // CSWGuiSwoopUpgrade::OnEnterAssemble
    0x1D065A, 0x1D0670, 0x1D0688, 0x1D069E, // CSWGuiSaveLoad::Constructor
    0x1D11AE, // CSWGuiSaveLoad::PopulateGameList
    0x1D18A1, 0x1D1BC8, // CSWGuiSaveLoad::PopulateGameLB
    0x1D3533, // CSWGuiSaveLoad::LoadGame
    0x1D4008, // CSWGuiSaveLoad::WriteGame
    0x1D4AAE, 0x1D4D36, // CSWGuiSaveLoad::ShowGame
    0x1D6A7C, 0x1D6AF3, 0x1D6CA5, // CSWGuiSaveLoadEntry::SetXboxTitle
    0x1D74EC, 0x1D7791, // CSWGuiSaveLoad::HandleSaveButton
    0x1D83D9, // CSWGuiSaveLoadEntry::FormatTimeToString
    0x1DEC3D, 0x1DEC84, // CSWGuiClassSelection::OnEnterButton
    0x1E16F5, // CSWGuiTitleMusic::Constructor
    0x1E5EFA, // CSWGuiInGameGameplay::SetDescription
    0x1E710A, // CSWGuiInGameAutoPause::SetDescription
    0x1E8384, // CSWGuiLevelUpCharGen::Constructor
    0x1F11D3, // CSWGuiKeyMapButton::SetDescription
    0x1F26D9, 0x1F27AE, // CSWGuiLevelUpPanel::OnPanelAdded
    0x1F2894, // CSWGuiLevelUpPanel::ShowGrantedPowers
    0x1F61D4, // CSWGuiQuickOrCustomPanel::SetDescription
    0x1F6A2F, 0x1F6A5E, 0x1F6B4E, // CSWGuiPowersLevelUp::Constructor
    0x1F771E, // CSWGuiPowersLevelUp::InitiatePowers
    0x1F7C4A, // CSWGuiPowersLevelUp::OnRecommendButton
    0x1F9332, 0x1F9361, 0x1F9451, 0x1F9532, 0x1F954E, // CSWGuiFeatsCharGen::Constructor
    0x1F9F4B, // CSWGuiFeatsCharGen::InitiateFeats
    0x1FA6CD, // CSWGuiFeatsCharGen::OnRecommendButton
    0x1FBA32, // CSWGuiSkillsCharGen::Constructor
    0x1FE0EE, 0x1FE148, 0x1FE18F, // CSWGuiSkillsCharGen::OnPlusButton
    0x1FE735, 0x1FE75D, // CSWGuiSkillsCharGen::OnEnterPointsButton
    0x1FF77F, 0x200F30, // CSWGuiAbilitiesCharGen::Constructor
    0x202DB4, // CSWGuiAbilitiesCharGen::SetDescription
    0x271472, // CSWSItem::AddAttackModifierProperties
    0x5159B3, // CSWGuiText::Load
};

constexpr uintptr_t classNames[] = {
    0x1DECF4, 0x1DEDDF, 0x1DEEB0, // CSWGuiClassSelection::OnEnterButton
};

constexpr uintptr_t forwarders[] = {
    0x12D391, // CSWGuiMessageBox::SetMessage_2
    0x12D3C9, // CSWGuiMessageBox::SetOkButtonMessage
    0x12D3E9, // CSWGuiMessageBox::SetCancelButtonMessage
    0x14032C, // CSWGuiLoadScreen::SetHint
    0x159538, 0x15958E, // CSWGuiInGameCredits::SetText
    0x18689B, // CSWGuiTutorialBox::SetMessage
    0x1952F4, // CSWGuiInGameAbilities::SetDescription_2
    0x1AC990, // CSWGuiFade::SetMsg
    0x1F8A74, // CSWGuiPowersLevelUp::SetDescription
    0x1FB284, // CSWGuiFeatsCharGen::SetDescription
};

constexpr uintptr_t forwardedLabels[] = {
    0x0D8C62, 0x0D8E08, 0x0D8E86, 0x0D8FB5, 0x0D904A, 0x0D9174, // CGuiInGame::SetDialogAnimations
    0x0D9209, 0x0D93EB, 0x0D9498, 0x0D9599, 0x0D9617, 0x0D977B, // CGuiInGame::SetDialogAnimations
    0x0D993D, 0x0D9A81, // CGuiInGame::SetDialogAnimations
    0x0D9BC4, 0x0D9C3C, // CGuiInGame::ResetDialogAnimations
    0x0D9D4A, 0x0D9DCA, 0x0D9EBA, 0x0D9F3A, // CGuiInGame::ResetTalkAnimations
    0x12E413, // CSWGuiControllerLossBox::OnPanelAdded
    0x1316CB, // CSWGuiInGameMenu::OnChangeCharacter
    0x132284, // CSWGuiDeathDisplay::OnLastSavePressed
    0x13B957, // CSWGuiMainMenu::Constructor
    0x14E405, // CSWGuiWagerPopup::HandleInputEvent
    0x150196, // CSWGuiPazaakStart::HandleInputEvent
    0x15048C, 0x15055B, // CSWGuiPazaakStart::HandleAcceptButton
    0x153EB8, // CSWGuiPazaakGame::HandleInputEvent
    0x154985, 0x1549B9, 0x154A5A, 0x154A8E, 0x154AC2, // CSWGuiPazaakGame::DoGameSequence
    0x15616C, // CSWGuiPazaakGame::HandleForfeitButton
    0x1669A1, 0x166A9D, // CSWGuiInGameGalaxyMap::Constructor
    0x1670D0, // CSWGuiInGameGalaxyMap::HandleInputEvent
    0x16B6F3, // CSWGuiOptionsGraphics::OnResolution
    0x1871EA, 0x1871FE, // CSWGuiTutorialBox::SetNextMessage
    0x18B345, // CSWGuiPartySelection::Constructor
    0x18BAAF, // CSWGuiPartySelection::HandleInputEvent
    0x18C844, 0x18C864, 0x18C878, // CSWGuiPartySelection::OnToggled
    0x18CA56, 0x18CA6A, // CSWGuiPartySelection::OnDone
    0x18FBBE, // CSWGuiInGameOptions::OnQuit
    0x194C58, // CSWGuiInGameAbilities::OnEnterPower
    0x1974A7, // CSWGuiInGameCharacter::Constructor
    0x19C454, // CSWGuiInGameInventory::OnControlSelected
    0x19C4E7, // CSWGuiInGameInventory::CantEquip
    0x19C577, // CSWGuiInGameInventory::NotUseable
    0x19C607, // CSWGuiInGameInventory::FullHealth
    0x19C697, // CSWGuiInGameInventory::SquadFullHealth
    0x19FD5B, 0x19FDFF, 0x19FED4, 0x19FFD0, 0x1A0070, // CSWGuiInGameEquip::OnSelectSlot
    0x1AA412, // CSWGuiStore::OnControlInvAButton
    0x1AC4B5, // CSWGuiFade::ResetFade
    0x1AD891, 0x1AD8FF, 0x1AD913, 0x1AD927, // CSWGuiInGameSoloModeQuery::SetQueryText
    0x1BAF18, 0x1BAFD1, // CSWGuiUpgrade::Constructor
    0x1BE725, // CSWGuiUpgrade::OnDisabledSelected
    0x1BFDA5, // CSWGuiUpgrade::OnSlotSelected
    0x1C4B89, // CSWGuiCreateItem::OnControlStoreAButton
    0x1C4FA3, 0x1C5294, // CSWGuiCreateItem::DeleteItemEntries
    0x1C9DD3, 0x1CA0AF, // CSWGuiCreateMedicalItem::OnControlStoreAButton
    0x1CC8A3, 0x1CC95C, // CSWGuiSwoopUpgrade::Constructor
    0x1D12DD, // CSWGuiSaveLoad::PopulateGameList
    0x1D1C8D, // CSWGuiSaveLoad::VerifyLoadGame
    0x1D4217, // CSWGuiSaveLoad::DeleteGame
    0x1D7600, // CSWGuiSaveLoad::HandleSaveButton
    0x1DDD5E, // CSWGuiClassSelection::Constructor
    0x1E8538, // CSWGuiLevelUpCharGen::Constructor
    0x1ED1E0, // CSWGuiMainCharGen::Constructor
    0x1F47C4, // CSWGuiCustomPanel::OnCancelPressed
    0x1F59F4, // CSWGuiQuickPanel::OnCancelPressed
    0x1F7A56, // CSWGuiPowersLevelUp::OnAcceptButton
    0x1FA355, // CSWGuiFeatsCharGen::OnAcceptButton
    0x1FE9B4, // CSWGuiSkillsCharGen::OnAcceptButton
    0x2017E1, // CSWGuiAbilitiesCharGen::OnMinusButton
    0x201CAA, // CSWGuiAbilitiesCharGen::OnPlusButton
    0x2024E4, // CSWGuiAbilitiesCharGen::OnAcceptButton
    0x2037B5, // CSWGuiPortraitCharGen::Constructor
    0x2054EB, // CSWGuiNameChargen::HandleDoneButton
    0x50D9A4, // CSWGuiPanel::OnPanelRemoved
    0x50EE17, // CSWGuiManager::PushModalPanel
    0x50EF12, // CSWGuiManager::PopModalPanel
    0x511355, 0x51136A, 0x5113E6, // CSWGuiManager::HandleMouseMove
    0x5124B0, // CSWGuiManager::SetTemporarilyDisableToolTip
    0x518BD5, // CSWGuiRadioButton::HandleLMouseDown
    0x51F426, // CSWGuiEditbox::SetFocus
};

constexpr uintptr_t cachedLabels[] = {
    0x0249D6, // CSWCCreature::EnableFeatForMenu
    0x02590A, 0x025A30, 0x025B56, 0x025C88, // CSWCCreature::GetSwappableImplants
    0x027D48, 0x027E06, // CSWCCreature::CreateUsableItemEntry
    0x02A203, // CSWCCreature::GetHostileInterfaceActions
    0x03B7CF, 0x03B8C7, 0x03B914, 0x03B961, 0x03B9EF, 0x03BB1F, // CClientExoAppInternal::AddFeedbackMessage
    0x03BC5C, 0x03BD8A, 0x03BE36, 0x03BEBD, 0x03BF69, 0x03BFB6, // CClientExoAppInternal::AddFeedbackMessage
    0x03C003, 0x03C053, 0x03C0A3, 0x03C0F3, 0x03C140, 0x03C190, // CClientExoAppInternal::AddFeedbackMessage
    0x03C1DD, 0x03C22A, 0x03C27A, 0x03C2C7, 0x03C317, 0x03C367, // CClientExoAppInternal::AddFeedbackMessage
    0x03C3EE, 0x03C51B, 0x03C617, 0x03C686, 0x03C7B2, 0x03C9D5, // CClientExoAppInternal::AddFeedbackMessage
    0x03CB32, 0x03CB89, 0x03CBD9, 0x03CC29, 0x03CC79, 0x03CCC6, // CClientExoAppInternal::AddFeedbackMessage
    0x03CD13, 0x03CD60, 0x03CDAD, 0x03CDFA, 0x03CE47, 0x03CE94, // CClientExoAppInternal::AddFeedbackMessage
    0x03CEE4, 0x03CF31, 0x03CF7E, 0x03CFCB, 0x03D018, 0x03D065, // CClientExoAppInternal::AddFeedbackMessage
    0x03D0B2, 0x03D141, 0x03D1F6, 0x03D243, 0x03D293, 0x03D2E3, // CClientExoAppInternal::AddFeedbackMessage
    0x03D333, 0x03D380, 0x03D3CD, 0x03D41A, 0x03D540, 0x03D58D, // CClientExoAppInternal::AddFeedbackMessage
    0x03D5DD, 0x03D62D, 0x03D67A, 0x03D6CA, 0x03D71A, 0x03D76A, // CClientExoAppInternal::AddFeedbackMessage
    0x03D7B7, 0x03D807, 0x03D857, 0x03D8A7, 0x03D8F7, 0x03D947, // CClientExoAppInternal::AddFeedbackMessage
    0x03D997, 0x03D9E4, 0x03DA34, 0x03DA84, 0x03DAD4, 0x03DB24, // CClientExoAppInternal::AddFeedbackMessage
    0x03DB74, 0x03DBC1, 0x03DC11, 0x03DC5E, 0x03DCAB, 0x03DCF8, // CClientExoAppInternal::AddFeedbackMessage
    0x03DD45, 0x03DD92, 0x03E5A3, 0x03E6B6, 0x03E804, 0x03E990, // CClientExoAppInternal::AddFeedbackMessage
    0x03EAE4, 0x03EC93, 0x03EEEB, 0x03F02F, 0x03F180, 0x03F2C5, // CClientExoAppInternal::AddFeedbackMessage
    0x03F315, 0x03F39C, 0x03F485, 0x03F531, 0x03F5B8, 0x03F68D, // CClientExoAppInternal::AddFeedbackMessage
    0x03F773, 0x03F859, 0x03F93F, 0x03FA28, 0x03FB0E, 0x03FBF4, // CClientExoAppInternal::AddFeedbackMessage
    0x03FCDA, 0x03FDC0, 0x03FEA6, 0x03FF55, 0x03FFA2, 0x03FFEF, // CClientExoAppInternal::AddFeedbackMessage
    0x040076, 0x040122, 0x04016F, 0x0401BC, 0x040209, 0x040256, // CClientExoAppInternal::AddFeedbackMessage
    0x0402A3, 0x0402F0, 0x04033D, 0x04062A, 0x0407BA, 0x040807, // CClientExoAppInternal::AddFeedbackMessage
    0x040BBA, 0x040C0A, 0x040D1E, 0x040E0E, 0x040EFE, 0x040FEB, // CClientExoAppInternal::AddFeedbackMessage
    0x0410DB, 0x0411CB, 0x0412BB, 0x0413AB, 0x04149B, 0x04158B, // CClientExoAppInternal::AddFeedbackMessage
    0x04167B, 0x041771, 0x04186D, 0x041966, 0x041A62, 0x041B5E, // CClientExoAppInternal::AddFeedbackMessage
    0x041C57, 0x041D50, 0x041E49, 0x041F45, 0x04203E, // CClientExoAppInternal::AddFeedbackMessage
    0x04A5A4, 0x04A602, 0x04A672, 0x04A6E8, 0x04A74F, // CClientExoAppInternal::AddFloatyText
    0x060F62, 0x061103, 0x0617EC, 0x061BBE, 0x061D5A, 0x061FDD, // CClientExoAppInternal::GetDefaultActions
    0x0621AD, 0x06238B, 0x062515, 0x0626EC, // CClientExoAppInternal::GetDefaultActions
    0x1079DC, 0x107B33, 0x107CB1, // CSWCDoor::GetTargetActions
    0x107F80, // CSWCDoor::GetDoorInterfaceMines
    0x1144DA, 0x114626, // CSWGuiTargetActionMenu::UpdateNameLabel
    0x11CDFF, 0x11CE63, 0x11D050, 0x11D18F, 0x11D2A0, 0x11D3F1, // CSWGuiMainInterface::Draw
    0x12F52C, 0x12F5C8, 0x12F637, 0x12F730, 0x12F7ED, 0x12F940, // CSWGuiStatusSummary::OnPanelAdded
    0x12F9C9, 0x12FD04, 0x13038C, 0x1303E8, // CSWGuiStatusSummary::OnPanelAdded
    0x136707, 0x136A44, 0x136BC2, // CSWCPlaceable::GetTargetActions
    0x136E90, // CSWCPlaceable::GetPlaceableInterfaceMines
    0x138920, 0x138A53, // CSWCTrigger::GetTargetActions
    0x190798, 0x190807, // CSWGuiInGameJournal::Constructor
    0x1A0B6E, // CSWGuiInGameEquip::OnEnterSlot
    0x1A0CC2, 0x1A11C5, // CSWGuiInGameEquip::ShowDescription
    0x1A32B1, 0x1A3426, // CSWGuiInGameEquip::OnItemSelected
    0x1A4699, // CSWGuiInGameEquip::ShowCantEquipMessage
    0x1A4FEE, 0x1A54E6, 0x1A5665, // CSWGuiInGameItemEntry::SetItem
    0x1A68D4, 0x1A690F, // CSWGuiContainer::SetContainer
    0x1A6DAC, 0x1A6DE4, // CSWGuiContainer::SetupGiveMode
    0x1A7D3F, 0x1A8033, 0x1A80AC, // CSWGuiStoreItemEntry::SetItem
    0x1ADD9E, 0x1ADEB6, // CSWGuiInGamePause::SetPauseReason
    0x1AE11C, 0x1AE1DE, // CSWGuiInGamePause::OnPanelAdded
    0x1B818F, // CSWGuiUpgradeSelection::OnItemEntered
    0x1BD0B7, // CSWGuiUpgrade::OnControlEntered
    0x1C0CA6, 0x1C10D6, 0x1C1296, // CSWUpgradeItemEntry::SetItem
    0x1CDFC5, // CSWGuiSwoopUpgrade::OnControlEntered
    0x1E8FC7, // CSWGuiLevelUpCharGen::SetNameString
    0x26B1DE, // CSWSItem::GetPropertyDescription
    0x26B435, 0x26B4A1, 0x26B89F, 0x26B912, // CSWSItem::GetKeyedPropertyString
    0x26C1A1, // CSWSItem::AddProperty
    0x26C7C7, // CSWSItem::GetSortedPropertyStrings
    0x26CAFC, 0x26D020, // CSWSItem::AddFeatRequirements
    0x26D665, // CSWSItem::AddGenderRequirements
    0x26DA85, // CSWSItem::AddSubraceRequirements
    0x26DEA5, // CSWSItem::AddPCRequirements
    0x26E315, 0x26E492, 0x26E575, 0x26E667, 0x26E761, 0x26E85C, // CSWSItem::AddAttributeRequirements
    0x26E957, // CSWSItem::AddAttributeRequirements
    0x26ECCD, 0x26EDB4, // CSWSItem::AddCNPCRequirements
    0x26EF73, 0x26F411, 0x26FB4E, 0x270041, 0x270D34, // CSWSItem::AddDamageProperties
    0x2711A9, // CSWSItem::AddRangeProperties
    0x2714BB, 0x27152B, 0x2715F9, 0x271668, 0x27177A, // CSWSItem::AddAttackModifierProperties
    0x271C5B, // CSWSItem::AddAttackBonusStrings
    0x271F4A, // CSWSItem::AddCriticalThreatProperties
    0x2724AA, 0x27263D, 0x272679, 0x2726B4, 0x272832, 0x272B6B, // CSWSItem::AddOnHitProperties
    0x272D8F, 0x272FC0, 0x2732D1, 0x273484, // CSWSItem::AddOnHitProperties
    0x273679, // CSWSItem::AddWeaponSizeProperties
    0x273A34, 0x273D9B, 0x2741BB, 0x274536, // CSWSItem::AddDefenceProperties
    0x2749BB, 0x274BBF, 0x274CBF, 0x27521C, 0x275873, 0x276D06, // CSWSItem::AddMiscellaneousProperties
    0x277280, 0x2772BC, 0x277382, 0x2773BE, 0x277682, // CSWSItem::AddMiscellaneousProperties
    0x277964, 0x277A40, 0x277B51, 0x277C61, 0x277D7B, 0x277EA7, // CSWSItem::GetDamageTypeString
    0x277FD2, 0x2780FE, 0x27822A, 0x278355, 0x278481, 0x2785AD, // CSWSItem::GetDamageTypeString
    0x363D49, 0x363DA4, // CSWSDoor::EventHandler
};
