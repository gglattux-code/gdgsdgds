#if defined _rodina_inventory_main_included
    #endinput
#endif
#define _rodina_inventory_main_included

stock GetInvSet(playerid)
{
	new count;
	for(new i; i < PI[playerid][pInvCell]; i++)
 		if(Inventory[playerid][0][i]) count++;

	return count;
}

cmd:cheeps(playerid) eatcheeps(playerid);
stock eatcheeps(playerid)
{
	if(GetCount(playerid, 18) < 1) return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас нет чипсов!");
	if(PI[playerid][pHeal])
		return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}В больнице нельзя!");

    if(Int_GetPlayerData(playerid, "itemtime") > Global_Time) return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Между использованием предметов должно пройти 3 секунды!");
    SetPVarInt(playerid, "itemtime", Global_Time+3);

	new Float:Health;
	GetPlayerHealth(playerid,Health);
	f(global_str, 100, "%s скушал(а) пачку чипсов", PN(playerid));
	ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
	if(Fullness[playerid] <= 95) GiveFullness(playerid,2);
	else SetFullness(playerid, 100);
	DeleteItem(playerid, 18, 1);
	ApplyAnimationEx(playerid,"FOOD","EAT_Burger",4.1,0,0,0,0,0,1);
    return 1;
}
cmd:jfish(playerid)
{
    if(GetCount(playerid, 549) < 1) return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас нет жареной рыбы!");
    if(PI[playerid][pHeal])
		return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}В больнице нельзя!");

    if(Int_GetPlayerData(playerid, "itemtime") > Global_Time) return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Между использованием предметов должно пройти 3 секунды!");
    SetPVarInt(playerid, "itemtime", Global_Time+3);

	new Float:Health;
	GetPlayerHealth(playerid,Health);
	f(global_str, 100, "%s съел(а) жареную рыбу", PN(playerid));
	ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
	if(Fullness[playerid] <= 95) GiveFullness(playerid,4);
	else SetFullness(playerid, 100);
	DeleteItem(playerid, 549, 1);
	return ApplyAnimationEx(playerid,"FOOD","EAT_Burger",4.1,0,0,0,0,0,1);
}

stock GiveColorCell(playerid)
{
	ColorSlotReset(playerid);
	
	new incar = IsPlayerInAnyVehicle(playerid), item = Inventory[playerid][0][PickInvent[playerid]];
	  
	if(!incar)
	{
		if(IsASkinInv(item))
		{
			PlayerTextDrawBackgroundColor(playerid, InvTextDraws[playerid][2], 0xd67373FF);
			PlayerTextDrawSetSelectable(playerid, InvTextDraws[playerid][2], 1);
			PlayerTextDrawHide(playerid, InvTextDraws[playerid][2]);
			ShowPlayerTD(playerid, InvTextDraws[playerid][2]);
			timeskin[playerid] = 1;
		}
		else if(IsAAks(item)) 
			timeaks[playerid] = ItemsInfo[item][itemAccesotySlot];
	}
	
	else
	{
		switch item do
		{
			case 554, 5797:
			{
				PlayerTextDrawBackgroundColor(playerid, InvTextDraws[playerid][2], 0xd67373FF);
				PlayerTextDrawSetSelectable(playerid, InvTextDraws[playerid][2], 1);
				PlayerTextDrawHide(playerid, InvTextDraws[playerid][2]);
				timeskin[playerid] = 2;
				return ShowPlayerTD(playerid, InvTextDraws[playerid][2]);
			}

			case 2354..2370, 762, 7366, 7367:
			{
				PlayerTextDrawBackgroundColor(playerid, CarInvTextDraws[playerid][item == 762 ? 9 : 8], 0xd67373FF);
				PlayerTextDrawSetSelectable(playerid, CarInvTextDraws[playerid][item == 762 ? 9 : 8], 1);
				PlayerTextDrawHide(playerid, CarInvTextDraws[playerid][item == 762 ? 9 : 8]);
				timeskin[playerid] = (item == 762 ? 4 : 3);
				return ShowPlayerTD(playerid, CarInvTextDraws[playerid][item == 762 ? 9 : 8]);
			}
		}

		new vehicle = GetPlayerVehicleID(playerid), veh = GetVehicleID(vehicle);
		if((item >= 7747 && item <= 7751) or IsALimitedKangaroo(item) or item == 4125 or item == 6518 or TextFind(ItemsInfo[item][itemName], "Виз. тюнинг") or TextFind(ItemsInfo[item][itemName], "Капот для ") or TextFind(ItemsInfo[item][itemName], "Спойлер для ") or TextFind(ItemsInfo[item][itemName], "Выхлоп для ") or (item >= 1030 && item <= 1071) or (item >= 2563 && item <= 2579) or (item >= 7123 && item <= 7133))
		{
			new carcell = -1;

			carcell = GetFreeSlotCarInv(veh, (item >= 1030 && item <= 1071) ? 10 : 0);

			if(carcell == -1) 
				return false;

			timeaks[playerid] = carcell;
			PlayerTextDrawBackgroundColor(playerid, CarInvSlot[playerid][carcell], 0xd67373FF);
			PlayerTextDrawSetSelectable(playerid, CarInvSlot[playerid][carcell], 1);
			PlayerTextDrawHide(playerid, CarInvSlot[playerid][carcell]);

			return ShowPlayerTD(playerid, CarInvSlot[playerid][carcell]);
		}
	}

	if(timeaks[playerid] == -1 || Int_GetPlayerData(playerid, "DialogOpen")) return false;
	PlayerTextDrawBackgroundColor(playerid, InvItemSlot[playerid][timeaks[playerid]], 0xd67373FF);
	ShowPlayerTD(playerid, InvItemSlot[playerid][timeaks[playerid]]);
	return PlayerPlaySound(playerid, 6801, 0, 0, 0);
}

stock GetFreeSlotCarInv(carid, type = 0)
{
	for(new i = type; i < 20; i++)
		if(CarInfo[carid][cInvCell][i] == 0) return i;

	return -1;
}

stock ColorSlotReset(playerid)
{
	if(timeskin[playerid])
		PlayerTextDrawBackgroundColor(playerid, InvTextDraws[playerid][2], 0x333333FF),
		ShowPlayerTD(playerid, InvTextDraws[playerid][2]),
		timeskin[playerid] = false;

	if(timeaks[playerid] == -1) return false;

	new td = timeaks[playerid];

	if(IsPlayerInHisVehicle(playerid))
	{
		PlayerTextDrawBackgroundColor(playerid, CarInvSlot[playerid][td], 0x333333FF);
		timeaks[playerid] = -1;
		return ShowPlayerTD(playerid, CarInvSlot[playerid][td]);
	}

	return UpdateInventoryAcessory(playerid, td), timeaks[playerid] = -1;
}

stock closeuse(playerid)
{
	for(new i = 0; i < 35; i++)
	{
		if(i < 8) DestroyPlayerTD(playerid, InvItemSlot[playerid][i]), DestroyPlayerTD(playerid, InvColorSlot[playerid][i]), DestroyPlayerTD(playerid, InvLevelSlot[playerid][i]), DestroyPlayerTD(playerid, InvLevelSlot[playerid][8 + i]);
		if(i < 7) for(new s; s < 3; s++) DestroyPlayerTD(playerid, UpgradeMenuSlot[playerid][i][s]);
		DestroyPlayerTD(playerid,InvTextDraws[playerid][i]);
		if(i < 7) DestroyPlayerTD(playerid, TDinv[playerid][i]);
		if(i < 18) DestroyPlayerTD(playerid, InventMenuTD[playerid][i]);
	}
	CancelSelectTextDraw(playerid);
	return PI[playerid][pInvPage] = 0;
}

stock ChangeModification(playerid)
{
	new slot = PickInvent[playerid];

	if(PlayerModification[playerid])
		AddItem(playerid, PlayerModification[playerid], 1);

	if(!(slot == InventoryMaxSlot+1))
	{
		PlayerModification[playerid] = Inventory[playerid][0][slot];
		Inventory[playerid][0][slot] = Inventory[playerid][1][slot] = false;
		InventSlotUpdate(playerid, PickInventSlot[playerid], slot);
	}
	else PlayerModification[playerid] = false;
	timeskin[playerid] = false;
	SetPlayerSkinEx(playerid, PI[playerid][pSkin][0]);
	UpdatePlayerDataInt(playerid, "ModificationPlayer", PlayerModification[playerid]);
	return false;
}

stock ChangeInventorySkin(playerid, slot_id = -1)
{
	if((PickInvent[playerid] == InventoryMaxSlot + 1 && !PI[playerid][pCustomInterface][4]) or IsPlayerInHisVehicle(playerid)) 
		return false;

    new id = (slot_id == -1 ? PickInvent[playerid] : slot_id), slot = PickInventSlot[playerid], skin = PI[playerid][pSkin][0];
	
	Inventory[playerid][0][InventoryMaxSlot-1] = GetSkinInfo(PI[playerid][pSkin][0], 4);
	Inventory[playerid][3][InventoryMaxSlot-1] = Inventory[playerid][3][id];
	Inventory[playerid][4][InventoryMaxSlot-1] = Inventory[playerid][4][id];

	PI[playerid][pSkin][0] = ItemsInfo[Inventory[playerid][0][id]][itemModel];

	SaveInventory(playerid);
	UpdatePlayerDataInt(playerid, "Skin", PI[playerid][pSkin][0]);
	
	if !(skin == 18) *then 
		Inventory[playerid][0][id] = Inventory[playerid][0][InventoryMaxSlot-1], Inventory[playerid][1][id] = 1, Inventory[playerid][3][id] = Inventory[playerid][3][InventoryMaxSlot-1], Inventory[playerid][4][id] = Inventory[playerid][4][InventoryMaxSlot-1];
	else
		Inventory[playerid][0][id] = Inventory[playerid][1][id] = Inventory[playerid][3][id] = Inventory[playerid][4][id] = 0;

	if(PI[playerid][pCustomInterface][4])
		executeEvent(playerid, 0, (str_f("window.executeEvent('event.inventory.playerInventory','[{\"action\":1,\"data\":{\"skin\":{\"model\":%i,\"background\":%i},\"security\":1}}]');", ItemsInfo[GetSkinInfo(PI[playerid][pSkin][0], 4)][itemModel], ItemsInfo[GetSkinInfo(PI[playerid][pSkin][0], 1)][itemColor]))),
		executeEvent(playerid, 0, (str_f("window.executeEvent('event.inventory.playerInventory', '[{\"action\":2,\"data\":{\"type\":4,\"items\":[{\"slot\":0%s}]}}]');", PI[playerid][pSkin][0] == 18 ? "" : (str_f(",\"item\":%i,\"amount\":1,\"text\":\"ID:%i\",\"available\":1,\"time\":0", GetSkinInfo(PI[playerid][pSkin][0], 1), PI[playerid][pSkin][0]))))), UpdateCellInventory(playerid, 0, 0, slot_id);

	else timeskin[playerid] = 0, InventSlotUpdate(playerid, slot, id);
	
	return SetPlayerSkinEx(playerid, PI[playerid][pSkin][0]);
}


stock ChangeModificationCar(playerid)
{
	if(!IsPlayerInHisVehicle(playerid)) return false;

    new veh = GetPlayerVehicleID(playerid),
		vehicle = GetVehicleID(veh),
		id = PickInvent[playerid],
		slot = PickInventSlot[playerid],
		slotId = (timeskin[playerid] - 2),
		number_text[4][24];

	
	if(!(id == InventoryMaxSlot+1))
	{
		switch(timeskin[playerid])
		{
			case 2,3,4:
			{
				new modif = CarInfo[vehicle][cInvCell][20 + slotId];
				CarInfo[vehicle][cInvCell][20 + slotId] = Inventory[playerid][0][id];

				if(modif)
				{
					if(timeskin[playerid] == 4)
						sscanf(VehicleInfo[veh][vNumber], "P<,>a<s[24]>[4]", number_text);

					AddItem(playerid, modif, 1, 0, strval(number_text[3]), 0, -1, 0, (str_f("%s|%s|%s", number_text[0], number_text[1], number_text[2])));
				}
				
				if(timeskin[playerid] == 4)
				{
					SetString(VehicleInfo[veh][vNumber], (str_f("%s,%s,%s,%d", InventoryNumber[playerid][0][id], InventoryNumber[playerid][1][id], InventoryNumber[playerid][2][id], Inventory[playerid][3][id])));
					sscanf(VehicleInfo[veh][vNumber], "P<,>a<s[24]>[4]", number_text);
					SetVehicleNumberPlates(veh, Inventory[playerid][3][id]+1, number_text[0], number_text[strval(number_text[3])]);
				}
				else OtherInstallTun(veh, CarInfo[vehicle][cInvCell][20 + slotId], slotId, !CarInfo[vehicle][cInvCell][20 + slotId] ? 1:0);

				ClearItem(playerid, GetInvID(playerid, slot, 0), 1);
				InventSlotUpdate(playerid, slot, id);
			}
		}
	}
	else if(!timeskin[playerid])
	{
		for(new s; s < 3; s++)
			if(CarInfo[vehicle][cInvCell][20 + s] && GetPVarInt(playerid, "slotId") == 20 + s) 
				slotId = s;

		if(!CarInfo[vehicle][cInvCell][20 + slotId]) 
			return false;

		if(slotId == 2)
			sscanf(VehicleInfo[veh][vNumber], "P<,>a<s[24]>[4]", number_text);

		OtherInstallTun(veh, CarInfo[vehicle][cInvCell][20 + slotId], slotId, 1),
		AddItem(playerid, CarInfo[vehicle][cInvCell][20 + slotId], 1, 0, strval(number_text[3]), 0, -1, 0, (str_f("%s|%s|%s", number_text[0], number_text[1], number_text[2])));
		CarInfo[vehicle][cInvCell][20 + slotId] = 0;
	}

	timeskin[playerid] = 0;
	return SetInventorySkin(playerid, slotId), SaveOwnableCar(vehicle);
}

stock SaveInvCar(vehicleid)
	return SQL("UPDATE `ownable` SET InvCell = '%s' WHERE ID = '%d'", Int_PackMassive(0, CarInfo[GetVehicleID(vehicleid)][cInvCell]), CarInfo[GetVehicleID(vehicleid)][cID]);


stock CheckInstallComponent(number, item)
{
    new type = -1;
    for(new i = 0; i < sizeof(HandlingDetail_data); i++)
    {
        if(HandlingDetail_data[i][data_ItemID] == item)
        {
            type = HandlingDetail_data[i][data_Type];
            break;
        }
    }
    for(new i = 0; i < 10; i++)
    {
        if(!CarInfo[number][cInvCell][i+10]) continue;
        for(new k; k < sizeof(HandlingDetail_data); k++) if(CarInfo[number][cInvCell][i+10] == HandlingDetail_data[k][data_ItemID] && HandlingDetail_data[k][data_Type] == type) return 1;
    }
    return -1;
}

stock PutVehAcc(playerid, vehicleid, click)
{
	new id = GetInvID(playerid, click, 0), vehId = GetVehicleID(vehicleid), carcell = GetFreeSlotCarInv(vehId, (Inventory[playerid][0][id] >= 1030 && Inventory[playerid][0][id] <= 1071) ? 10 : 0);

	for(new i; i < sizeof(kangarooVehicleInfo); i++)
		if(GetMassiveArray(CarInfo[vehId][cInvCell], kangarooVehicleInfo[i][kItemId]) != -1)
			{ carcell = GetMassiveArray(CarInfo[vehId][cInvCell], kangarooVehicleInfo[i][kItemId]); AddItem(playerid, CarInfo[vehId][cInvCell][carcell], 1); break; }

    if(1030 <= Inventory[playerid][0][id] <= 1071)
	{
		new list[2];
		list[1] = -1;
		for new i; i < 10; i++ do
		{
			if(!CarInfo[vehId][cInvCell][i+10] && list[1] == -1)
				list[1] = i+10;

			if(CarInfo[vehId][cInvCell][i+10] != 0)
				list[0]++;
		}
		if(CheckInstallComponent(GetVehicleID(GetPlayerVehicleID(playerid)), Inventory[playerid][0][id]) != -1) return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Предмет этого типа уже установлен");
		
		if(list[0] == 10)
			return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Не хватает места!");

		carcell = list[1];
	}
	CarInfo[vehId][cInvCell][carcell] = Inventory[playerid][0][id];
	CarInfo[vehId][cInvCellColor][carcell] = Inventory[playerid][2][id];

	ClearItem(playerid, id, Inventory[playerid][1][id]);


	if(PI[playerid][pCustomInterface][4] != 1)
		UpdateCarSlotTD(playerid, CarInvSlot[playerid][carcell], carcell, CarInvText[playerid][carcell], CarInvLevel[playerid][carcell]);

	else
	{
		global_str = "";

		for(new i; i < 10; i++)
			f(global_str, sizeof(global_str), "%s{\"slot\":%i,\"available\":1%s%s", global_str, i, CarInfo[GetVehicleID(GetPlayerVehicleID(playerid))][cInvCell][i + 10] == 0 ? "}" : (str_f(",\"item\":%i,\"amount\":1,\"text\":\"\",\"time\":0}", CarInfo[GetVehicleID(GetPlayerVehicleID(playerid))][cInvCell][i + 10])), i == 9 ? ("") : (","));
		
		if(GetPlayerLauncher(playerid) != 2) executeEvent(playerid, 0, (str_f("window.executeEvent('event.inventory.playerInventory', '[{\"action\":2,\"data\":{\"type\":15,\"items\":[%s]}}]');", global_str)));
		else eventMobile(playerid, {66, 0}, (str_f("{\"type\":15,\"items\":[%s],\"max_slot\":10}", global_str)));

		
		global_str = "";

		for(new i; i < 10; i++)
			f(global_str, sizeof(global_str), "%s{\"slot\":%i,\"available\":1%s%s", global_str, i, CarInfo[GetVehicleID(GetPlayerVehicleID(playerid))][cInvCell][i] == 0 ? "}" : (str_f(",\"item\":%i,\"amount\":1,\"text\":\"\",\"time\":0}", CarInfo[GetVehicleID(GetPlayerVehicleID(playerid))][cInvCell][i])), i == 9 ? ("") : (","));
		
		if(GetPlayerLauncher(playerid) != 2) executeEvent(playerid, 0, (str_f("window.executeEvent('event.inventory.playerInventory', '[{\"action\":2,\"data\":{\"type\":14,\"items\":[%s]}}]');", global_str)));
		else eventMobile(playerid, {66, 0}, (str_f("{\"type\":14,\"items\":[%s],\"max_slot\":10}", global_str)));
		
	}

	OtherInstallTun(vehicleid, CarInfo[vehId][cInvCell][carcell], -1, 0, CarInfo[vehId][cInvCellColor][carcell]);

	return InventSlotUpdate(playerid, click, id), SaveOwnableCar(vehId);
}

stock PutAcc(playerid, td, ac, slot_id = -1)
{
	new id = (slot_id != -1 ? slot_id : GetInvID(playerid, td, 0));
    if(id < 0 || id >= PI[playerid][pInvCell] || !Inventory[playerid][0][id]) return false;
    if(AksSlot[playerid][0][ac] && !DeletePlayerAccessory(playerid, ac))
        return InventSlotUpdate(playerid, td, PickInvent[playerid]), false;
    AksDel[playerid][ac] = 0;
	
	AksSlot[playerid][0][ac] = Inventory[playerid][0][id];
	AksSlot[playerid][1][ac] = Inventory[playerid][4][id];
	AksSlot[playerid][2][ac] = Inventory[playerid][5][id];
	AksSlot[playerid][3][ac] = Inventory[playerid][2][id];
	AksSlot[playerid][4][ac] = Inventory[playerid][3][id];

	Aks_ArendaInfo_INT[playerid][0][ac] = ArendaInfo_INT[playerid][0][id];
	Aks_ArendaInfo_INT[playerid][1][ac] = ArendaInfo_INT[playerid][1][id];
 	
	SetPlayerAccessory(playerid, AksSlot[playerid][0][ac], ac);
	UpdateInventoryAcessory(playerid, ac);
    if(ac == 2 || ac == 3) Treasure_EquipmentChanged(playerid);

	ArendaInfo_INT[playerid][0][id] = 0;
	ArendaInfo_INT[playerid][1][id] = 0;

	if(ac == 6)
		SetPVarInt(playerid, "updateArmourTime", 25 + randomF(5, 10));
	
	if(addskate[playerid] && AksSlot[playerid][0][ac] == 421 && IsPlayerAttachedSlotUsedEx(playerid, 6))
		RemovePlayerAttachedObject(playerid, 6), addskate[playerid] = 0;
	
	ClearItem(playerid, id, 1);
	timeaks[playerid] = -1;
	PlayerPlaySound(playerid, 6801, 0.0, 0.0, 0.0);
    ApplyAnimationEx(playerid,"goggles","goggles_put_on", 4.1, 0, 0, 0, 0, 0, 1);

	return SaveInventory(playerid);
}

stock GetCount(playerid, id)
{
	new s;
	for(new j; j < PI[playerid][pInvCell]; j++) 
	{
		if(Inventory[playerid][0][j] == id && id == 3207) s = s + Inventory[playerid][1][j];
		else if(Inventory[playerid][0][j] == id && !InventSlotUse[playerid][j]) s = s + Inventory[playerid][1][j];
	}
	return s;
}

public: IsPlayerInWater(playerid)
{
	new Float:FXF_wpos[3];
    GetPlayerPos(playerid,FXF_wpos[0],FXF_wpos[1],FXF_wpos[2]);
    if((FXF_wpos[2] > 0.00) || IsPlayerInZone(playerid,1808.2019,1424.5392,-2230.5024,-2347.7979)) { return 0; }
    else if((FXF_wpos[2] < 0.00) && (FXF_wpos[2] > -1.00)) { return 1; }
    else if(FXF_wpos[2] < -1.00) { return 2; }
    return 0;
}

public: IsPlayerInZone(playerid, Float:minX, Float:minY, Float:maxX, Float:maxY)
{
    new Float:FXF_ZoneX, Float:FXF_ZoneY, Float:FXF_ZoneZ;
    GetPlayerPos(playerid, FXF_ZoneX, FXF_ZoneY, FXF_ZoneZ);

    if((FXF_ZoneX >= minX && FXF_ZoneX <= maxX) && (FXF_ZoneY >= minY && FXF_ZoneY <= maxY) && FXF_ZoneZ <= 500)
        return 1;
    
    return 0;
}

cmd:trade(playerid, data[])
{
	if(PI[playerid][pLevel] < 2) return SCM(playerid, COLOR_RED, "[Ошибка]{FFFFFF} Функция обмена товарами доступна со 2-го уровня.");
	else if(!(GetDataTrade(playerid, tradePlayer) == INVALID_PLAYER_ID)) return SCM(playerid, COLOR_RED, "[Ошибка]{FFFFFF} Вы уже с кем-то торгуетесь!");
	
	extract data -> new player:target; else
		return SCM(playerid, COLOR_RED, "[Информация] {FFFFFF}Используй: /trade [ID]");

	

	if(!SettingData[target][sdActionTrade]) 
		return SCM(playerid, COLOR_OLDRED, "[Ошибка] {FFFFFF}Данный игрок отключил возможность предложения об обмене!");
	
	if(PI[playerid][pDemorgan] or PI[target][pDemorgan])
    	return SCM(playerid, COLOR_OLDRED, "[Ошибка] {FFFFFF}Вы не можете обмениваться/передавать вещи в этом месте!");

	else if(tradeopen{playerid} or tradeopen{target}) return false;
	
	else if(!(GetDataTrade(target, tradePlayer) == INVALID_PLAYER_ID)) return SCM(playerid, COLOR_RED, "[Ошибка]{FFFFFF} Игрок уже торгует!");
	
	else if(GetDataTrade(target, tradeLastTime) > Global_Time) return SCMF(playerid, COLOR_RED, "[Ошибка]{FFFFFF} Игрок совсем недавно совершал торговлю. Подождите ещё %d секунд", GetDataTrade(target, tradeLastTime) - Global_Time);
	
	SCMF(playerid, COLOR_YELLOW, "Вы предложили %s[%d] совершить торговлю, ожидайте ответа!", PN(target), target);

	SetDataTrade(target, tradeTime, 10);
	SetDataTrade(target, tradeAccept, 0);
	SetDataTrade(target, tradePlayer, playerid);
	SetDataTrade(playerid, tradePlayer, target);
	SetDataTrade(playerid, tradeSendTrade, true);
	SetDataTrade(target, tradeTimer, CallTimeOutFunction("UpdateTrade", 1000, true, "d", target));
	return SPDF(target, 7372, DIALOG_STYLE_MSGBOX, "{AFAFAF}Торговля", "{FFFFFF}Игрок %s[%d] предлагает вам торговлю.\nУ вас есть 10 секунд на ответ", "Принять", "Отмена", PN(playerid), playerid);
}

public: UpdateTrade(playerid)
{
	new id = GetDataTrade(playerid, tradePlayer), time = GetDataTrade(playerid, tradeTime) - 1;
	
	if(!IsPlayerConnected(playerid) or !IsPlayerConnected(id)) time = 0;
	
	SetDataTrade(playerid, tradeTime, time);

	switch time do
	{
		case 1..10: SPDF(playerid, 7372, DIALOG_STYLE_MSGBOX, "{AFAFAF}Торговля", "{FFFFFF}Игрок %s[%d] предлагает вам торговлю.\nУ вас есть %d секунд на ответ", "Принять", "Отмена", PN(id), id, time);
		default: AcceptTrade(playerid, false);
	}
}

stock AcceptTrade(playerid, bool:status = false)
{
	if(!status)
	{
		new target = GetDataTrade(playerid, tradePlayer);
		SetDataTrade(playerid, tradeTime, 0);
		SetDataTrade(playerid, tradeAccept, 0);

		if(!(target == INVALID_PLAYER_ID))
			SetDataTrade(target, tradePlayer, INVALID_PLAYER_ID),
			SCMF(target, COLOR_YELLOW, "Игрок %s[%d] отказался от вашего предложения торговли.", PN(playerid), playerid);

		SetDataTrade(playerid, tradePlayer, INVALID_PLAYER_ID);
		ShowPlayerDialog(playerid, -1, 0, " ", " ", " ", " ");
	}
	return KillTimer(GetDataTrade(playerid, tradeTimer));
}
	
stock ShowTrade(playerid, targetid)
{
	if tradeopen{playerid} *then
		return false;

	if(PI[playerid][pCustomInterface][4])
	{
		tradeopen{playerid} = true;

    	switch(GetPlayerLauncher(playerid)) 
		{
      		case 1: 
			{
        		executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', `[\"Inventory\"]`);");
        		executeEvent(playerid, 0, "window.executeEvent('event.inventory.setPlayerInventoryVisible', `[true]`);");
        		executeEvent(playerid, 0, (str_f("window.executeEvent('event.inventory.playerInventory', `[{\"action\":0,\"data\":{\"name\":\"%s (%i)\"}}]`);", PN(targetid), targetid)));
      		}
      		case 2: HideAddVisualMenu(playerid), eventMobile(playerid, {57, 0}, (str_f("{\"name\":\"%s (%i)\"}", PN(targetid), targetid)));
    	}
		sendInventoryTradeItems(playerid, targetid);
		return true;
	}

	HideTrade(playerid);
	tradeopen{playerid} = true;	

	#include <textdraws/cataloges/TradeTextDraws>
	PlayerTextDrawSetString(playerid, TradeTD[playerid][4], PN(playerid));
	PlayerTextDrawSetString(playerid, TradeTD[playerid][11], PN(targetid));

	for(new i; i < sizeof TradeTD[]; i++) ShowPlayerTD(playerid, TradeTD[playerid][i]);
	for(new i; i < sizeof KletkaTrade[]; i++) ShowPlayerTD(playerid, KletkaTrade[playerid][i]);
	ShowInventoryPage(playerid, 627.401672, 101.500000, E_INVENTORY_TYPE_TRADE);
	SelectTextDraw(playerid, PI[playerid][pSelectTD]);
	return true;
}

stock HideTrade(playerid, reason = 0)
{
	if(PI[playerid][pCustomInterface][4])
	{
		if(tradeopen{playerid})
			cursorPlayer(playerid, GetPlayerLauncher(playerid) !=2 ? 1 : 57, false);
	}
	else
	{
		for(new i, slot; i < sizeof(TradeTD[]); i++) 
		{
			DestroyPlayerTD(playerid, TradeTD[playerid][i]);
			if(i < 20)
				DestroyPlayerTD(playerid, KletkaTrade[playerid][i]),
				DestroyPlayerTD(playerid, KletkaTradeText[playerid][i]),
				DestroyPlayerTD(playerid, KletkaTradeText[playerid][20 + i]),
				DestroyPlayerTD(playerid, KletkaTradeLevel[playerid][i]);
		}

	}
	for(new i, slot; i < 10; i++)
	{
		slot = TradeInfo[playerid][tradeItem][i];
		if(!(slot == -1) && InventSlotUse[playerid][slot])
			InventSlotUse[playerid][slot] = false;
				
		TradeInfo[playerid][tradeItem][i] = 
		TradeInfo[playerid][tradeItemCount][i] = -1;
	}
	

	if(reason)
	{
		SCM(playerid, COLOR_OLDRED, "Вы отменили сделку");
		new target = GetDataTrade(playerid, tradePlayer);
		if(!(target == INVALID_PLAYER_ID))
			SCMF(target, COLOR_OLDRED, "%s[%d] отменил сделку", PN(playerid), playerid),
			HideTrade(target), CancelSelectTextDraw(target),
			SetDataTrade(target, tradePlayer, INVALID_PLAYER_ID),
			SetDataTrade(target, tradeSendTrade, false);
		
		SetDataTrade(playerid, tradeSendTrade, false);
		SetDataTrade(playerid, tradePlayer, INVALID_PLAYER_ID);

		CancelSelectTextDraw(playerid);
	}

	SetDataTrade(playerid, tradeSEND, 0);
	SetDataTrade(playerid, tradeSendId, 0);
	tradeopen{playerid} = false;

	HideInventoryPage(playerid, true, true);
	
	return SetDataTrade(playerid, tradeLastTime, Global_Time + 10);
}

stock ClearTrade(playerid)
{
	SetDataTrade(playerid, tradeAccept, 0);
	SetDataTrade(playerid, tradeTime, 0);
	SetDataTrade(playerid, tradeSendTrade, false);
	return SetDataTrade(playerid, tradePlayer, INVALID_PLAYER_ID);
}

stock TradeSlotUpdate(playerid, td, item, slot)
{
	for(new i; i < 2; i++)
	{
		if(i == 1)
			td += 10, playerid = GetDataTrade(playerid, tradePlayer);

		PlayerTextDrawFont(playerid, KletkaTrade[playerid][td], ItemsInfo[item][itemCustom] == 2 ? 100 : 5);

		PlayerTextDrawSetPreviewModel(playerid, KletkaTrade[playerid][td], IsASkinInv(item) ? GetSkinInfo(ItemsInfo[item][itemModel]) : ItemsInfo[item][itemModel]),
		PlayerTextDrawSetPreviewRot(playerid, KletkaTrade[playerid][td], ItemsInfo[item][itemRotation][0], ItemsInfo[item][itemRotation][1], ItemsInfo[item][itemRotation][2], ItemsInfo[item][itemRotation][3]);

		PlayerTextDrawSetSelectable(playerid, KletkaTrade[playerid][td], !item ? false : true);
		PlayerTextDrawColor(playerid, KletkaTrade[playerid][td], !item ? 0x999999FF : 0xFFFFFFFF);
		PlayerTextDrawBackgroundColor(playerid, KletkaTrade[playerid][td], ItemsInfo[item][itemColor]);

		if(item) UpdateCellInventory(playerid, 5, td, slot, KletkaTrade[playerid][td], KletkaTradeText[playerid][td], KletkaTradeLevel[playerid][td], false, KletkaTradeText[playerid][20 + td]);
		else DestroyPlayerTD(playerid, KletkaTradeText[playerid][td]), DestroyPlayerTD(playerid, KletkaTradeText[playerid][20 + td]), DestroyPlayerTD(playerid, KletkaTradeLevel[playerid][td]);

		ShowPlayerTD(playerid, KletkaTrade[playerid][td]);
	}
	return true;
}

cmd:balon(playerid, params[])
{
	if(GetCount(playerid, 7332) < 1) return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас нет балончика с краской");
	SPD(playerid,2393,1, "Введите цвет","{FFFFFF}Введите цвет 1 и цвет 2 через запятую\n{9ACD32}- Пример: {0AD6FF}132,132","Далее", "Отмена");
	return 1;
}
cmd:checkinv(playerid, params[])
{
	new id;
    if(sscanf(params,"d",id)) return SCM(playerid, COLOR_OLDRED, "Используй: /checkinv [id]");
    if(!pTemp[id][tAuthorized]) return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Игрока нет в сети!");
    CheckItemInv(playerid, id);
	return 1;
}

stock CheckItemInv(playerid, giveplayerid)
{
	global_str = "{ffcd66}[слот] Название\t{ffcd66}Количество\n";
	
	
	for(new i; i < PI[playerid][pInvCell]; i ++)
	{
		if(!Inventory[giveplayerid][0][i])
			continue;
		
		if(Inventory[giveplayerid][1][i] == 1)
			f(global_str, sizeof(global_str), "%s\n{FFFFFF}[%d] %s%s\t \n", global_str, i, ItemsInfo[Inventory[giveplayerid][0][i]][itemName], Inventory[giveplayerid][4][i] ? (str_f(" (+%d)", Inventory[giveplayerid][4][i])):"");
		else 
			f(global_str, sizeof(global_str), "%s\n{FFFFFF}[%d] %s%s\t{9090dd}[%d шт.]\n", global_str, i, ItemsInfo[Inventory[giveplayerid][0][i]][itemName], Inventory[giveplayerid][4][i] ? (str_f(" (+%d)", Inventory[giveplayerid][4][i])):"", Inventory[giveplayerid][1][i]);
	}
	
	format(mysql_string, 64, "{b59d4f}%s [ID:%d]", PN(giveplayerid), giveplayerid);
	
	return SPD(playerid, 0, DIALOG_STYLE_TABLIST_HEADERS, mysql_string, global_str, "Выход", "");
}

cmd:removeitem(playerid, data[])
{
   	extract data -> new player:id, slot; else 
		return SCM(playerid, COLOR_OLDRED, "Используй: /removeitem [id] [slot]");
	
	slot -= 1;

	if(!IsPlayerOnline(id))
		return false;

	else if(GetInvSet(playerid) >= PI[playerid][pInvCell])
		return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас не хватает места в инвентаре!");

	else if(!(0 <= slot <= PI[id][pInvCell])) 
		return false;
	
	else if(!Inventory[id][0][slot])
		return false;
	
	SCMF(id, COLOR_RED, "A: %s забрал у вас %s (%d шт.)", PN(playerid), ItemsInfo[Inventory[id][0][slot]][itemName], Inventory[id][1][slot]);
	SCMF(playerid, COLOR_GREEN, "Вы успешно забрали у %s %s (%d шт.) из слота %d!", PN(id), ItemsInfo[Inventory[id][0][slot]][itemName], Inventory[id][1][slot], slot + 1 );
	SAMF(COLOR_OLDRED, "[%s] забрал у игрока %s[%d] предмет %s (%d шт.) из слота %d", PN(playerid), PN(id), id, ItemsInfo[Inventory[id][0][slot]][itemName], Inventory[id][1][slot], slot + 1);
	
	AddItem(playerid, Inventory[id][0][slot], Inventory[id][1][slot], Inventory[id][2][slot], Inventory[id][3][slot], Inventory[id][4][slot], Inventory[id][5][slot]);
	Inventory[id][0][slot] = Inventory[id][1][slot] = Inventory[id][2][slot] = Inventory[id][3][slot] = Inventory[id][4][slot] = Inventory[id][5][slot] = Inventory[id][6][slot] = 0;

	SaveInventory(id), SaveInventory(playerid);
  	
	return true;
}

cmd:removeinv(playerid, data[])
{
	extract data -> new player:id; else
		return SCM(playerid, COLOR_OLDRED, "Используйте: /removeinv [id игрока]");

	if(!IsPlayerOnline(id))
		return false;

	for(new i; i < PI[id][pInvCell]; i++) ClearItem(id, i, Inventory[id][1][i]);
	
	SCMF(playerid, -1, "Действие выполнено, вы удалили инвентарь игроку %s", PN(id));
	SCMF(id, COLOR_OLDRED, "[Информация] {FFFFFF}Ваш инвентарь был полностью очищен за нарушение правил сервера! [%s]", PN(playerid));
	
	format(global_str, 150, "A: %s очистил инвентарь %s", PN(playerid), PN(id));
	SendAdminsMessage(COLOR_GREY, global_str);

	Inventory[id][0][0] = 26;
	Inventory[id][1][0] = 1;
	
	return SaveInventory(id);
}

stock SaveInventory(playerid)
{
	if(!IsPlayerOnline(playerid)) 
		return false;

	SQL("UPDATE `accounts` SET `InventoryItem` = '%s', `InventoryCount` = '%s', `InventoryColor` = '%s', `InventoryId` = '%s', `InventoryEnchant` = '%s', `InventoryMending` = '%s', `InventoryTimer` = '%s', `Arend_Info` = '%s', `Arend_Time` = '%s' WHERE `ID` = '%d'", Int_PackMassive(0, Inventory[playerid][0]), Int_PackMassive(1, Inventory[playerid][1]), Int_PackMassive(2, Inventory[playerid][2]), Int_PackMassive(3, Inventory[playerid][3]), Int_PackMassive(4, Inventory[playerid][4]), Int_PackMassive(5, Inventory[playerid][5]), Int_PackMassive(6, Inventory[playerid][6]), Int_PackMassive(7, ArendaInfo_INT[playerid][0]), Int_PackMassive(8, ArendaInfo_INT[playerid][1]), PI[playerid][pID]);

    return SavePlayerAccessory(playerid);
}

stock SaveNumbers(playerid)
{
	global_str[0] = EOS, SQL_STRING[0] = EOS, mysql_string[0] = EOS;

	for(new i; i < InventoryMaxSlot; i ++)
	{
		f(global_str, sizeof(global_str), "%s%s,", global_str, strlen(InventoryNumber[playerid][0][i]) > 0 ? InventoryNumber[playerid][0][i] : "0");
		f(SQL_STRING, sizeof(SQL_STRING), "%s%s,", SQL_STRING, strlen(InventoryNumber[playerid][1][i]) > 0 ? InventoryNumber[playerid][1][i] : "0");
		f(mysql_string, sizeof(mysql_string), "%s%s,", mysql_string, strlen(InventoryNumber[playerid][2][i]) > 0 ? InventoryNumber[playerid][2][i] : "0");
	}

	return SQL("UPDATE `accounts` SET `InventoryNumber` = '%s', `InventoryNumberRegion` = '%s', `InventoryNumberRegionType` = '%s' WHERE `ID` = '%d'", global_str, SQL_STRING, mysql_string, PI[playerid][pID]);
}
	
stock SaveMasiveTimer(playerid)
{
	global_str = "";

	for(new i; i < 7; i++)
		f(global_str, 400, "%s%d,", global_str, GetMasiveTimer(playerid, i));
	
	return SQL("UPDATE `accounts` SET `SecondTimers` = '%s' WHERE `ID` = '%d'", global_str, PI[playerid][pID]);
}

stock GetMasiveTimer(playerid, int)
	return PlayerTimerItem[playerid][int];

stock NullMasiveTimer(playerid)
{
	for(new i; i < 7; i++)
		PlayerTimerItem[playerid][i] = 0;

	return false;
}

stock RewardSet(playerid, id, value)
{
	if(RewardDone[playerid][id]) 
		return false;

	RewardProgress[playerid][id] += value;

	if(RewardProgress[playerid][id] > Reward[id][rewCount]) 
		RewardProgress[playerid][id] = Reward[id][rewCount];

	if(Reward[id][rewCount] == RewardProgress[playerid][id]) 
		RewardDone[playerid][id] = 1, AddItem(playerid, 233, Reward[id][rewPrize]);

	SaveRewards(playerid);
	return 0;
}

new testErInv;

stock SaveRewards(playerid)
{
	f(global_str, 150, "SELECT * FROM `rewards` WHERE `Name` = '%s'",PN(playerid));
	new Cache:result = mysql_query(mysql, global_str);
	
	new value = cache_num_rows();
	
	if(!value)
		SQL("INSERT INTO `rewards` (`Name`,`QuestProgress`,`QuestDone`) VALUES ('%s','%s','%s')", PN(playerid), Int_PackMassive(0, RewardProgress[playerid]), Int_PackMassive(1, RewardDone[playerid]));
	else 
		SQL("UPDATE `rewards` SET `QuestProgress`='%s', `QuestDone`='%s' WHERE `Name` = '%s'", Int_PackMassive(0, RewardProgress[playerid]), Int_PackMassive(1, RewardDone[playerid]), PN(playerid));
		
	cache_delete(result);
	
    return 0;
}

public: LoadRewards(playerid)
{
	new value = cache_num_rows();
	if(!value) return 1;

	global_str = "";
   	cache_get_value_name(0, "QuestProgress", global_str), sscanf(global_str, "p<,>a<i>[25]", RewardProgress[playerid]);
	cache_get_value_name(0, "QuestDone", global_str), sscanf(global_str, "p<,>a<i>[25]", RewardDone[playerid]);
	return 1;
}

stock SavePlayerAccessory(playerid)
	return SQL("UPDATE `accounts` SET `AccessoryItem` = '%s', `AccessoryEnchant` = '%s', `AccessoryMending` = '%s', `AccessoryColor` = '%s', `AccessoryStripe` = '%s', `Arend_Info_Use` = '%s', `Arend_Time_Use` = '%s' WHERE `ID` = %d;", Int_PackMassive(0, AksSlot[playerid][0]), Int_PackMassive(1, AksSlot[playerid][1]), Int_PackMassive(2, AksSlot[playerid][2]), Int_PackMassive(3, AksSlot[playerid][3]), Int_PackMassive(4, AksSlot[playerid][4]), Int_PackMassive(6, Aks_ArendaInfo_INT[playerid][0]), Int_PackMassive(7, Aks_ArendaInfo_INT[playerid][1]), PI[playerid][pID]);

stock ShowInvent(playerid)
{
    InventoryFullDebug(playerid);
    
	if(!GetInventoryType(playerid, E_INVENTORY_TYPE_NONE) && GetPlayerLauncher(playerid) != 2) 
		return SCM(playerid, COLOR_OLDRED, "[Ошибка] {FFFFFF}У вас уже открыт инвентарь!");

	else if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		AksDel[playerid][5] = 1, RemovePlayerAttachedObject(playerid, 5), SpeedometrSetting(playerid);

	InventoryOpen{playerid} = true;

	if(PI[playerid][pCustomInterface][4] && !tradeopen{playerid} && !EnchantWork{playerid})
		sendInventoryCEF(playerid), InventoryPage[playerid] = E_INVENTORY_TYPE_PLAYER;

	else
	{
		for(new s,i; s < PI[playerid][pInvCell]; s++)
		{
			i = GetInvID(playerid, s, 1);
			if(Inventory[playerid][1][i] < 1) Inventory[playerid][1][i] = Inventory[playerid][0][i] = 0;
			if(!Inventory[playerid][0][i] && Inventory[playerid][1][i]) Inventory[playerid][1][i] = 0;
			if(s < 8) DestroyPlayerTD(playerid, InvItemSlot[playerid][s]), DestroyPlayerTD(playerid, InvColorSlot[playerid][s]), DestroyPlayerTD(playerid, InvLevelSlot[playerid][s]), DestroyPlayerTD(playerid, InvLevelSlot[playerid][8 + s]);
			if(s < 35) DestroyPlayerTD(playerid, InvTextDraws[playerid][s]);
			if(s < 18) DestroyPlayerTD(playerid, InventMenuTD[playerid][s]);
			if(s < 7) 
			{
				for(new j; j < 3; j++) DestroyPlayerTD(playerid, UpgradeMenuSlot[playerid][s][j]);

				DestroyPlayerTD(playerid, TDinv[playerid][s]); 
			}
			if(s < 36) 
			{
				DestroyPlayerTD(playerid, Kletka[playerid][s]);
				DestroyPlayerTD(playerid, KletkaText[playerid][s]);
				DestroyPlayerTD(playerid, KletkaText[playerid][36 + s]);
				DestroyPlayerTD(playerid, KletkaLevel[playerid][s]);
			}
			if(s < 5) TextDrawHideForPlayer(playerid, Logotype[s]), DestroyPlayerTD(playerid, InvPageTD[playerid][s]);
		}

		SetPVarInt(playerid, "Kletki", 0);
		PI[playerid][pInvPage] = 0;


		ShowInventoryTextDraw(playerid, 462.401703, 101.500000);

		ShowInventoryPage(playerid, testErInv ? 485.251709 : 629.401672, testErInv ? 181.850891 : 101.500000);

		PickInvent[playerid] = InventoryMaxSlot+1;
		timeaks[playerid] = -1;
		SelectTextDraw(playerid, PI[playerid][pSelectTD]);
	}

	return Int_SetPlayerData(playerid, "InvLastOpen", Global_Time + 2);
}

stock GetInventoryType(playerid, type)
	return (InventoryPage[playerid] == type);

stock UpdateCarSlotTD(playerid, PlayerText:td, slot, &PlayerText:td_text, &PlayerText:td_text2, bool:upper_slot = false)
{
    new vehicleid = GetPlayerVehicleID(playerid);
    if(vehicleid <= 0 || !IsValidVehicle(vehicleid) || !IsPlayerInHisVehicle(playerid)) return 0;
    if(slot < 0 || slot >= 23) return 0;

    new carid = GetVehicleID(vehicleid);
    if(carid < 0 || carid >= MAX_VEHICLES || CarInfo[carid][cID] == -1) return 0;

    new item = CarInfo[carid][cInvCell][slot];
    if(item < 0 || item >= sizeof(ItemsInfo)) item = 0;

    PlayerTextDrawSetPreviewModel(playerid, td, ItemsInfo[item][itemModel]);
    PlayerTextDrawSetPreviewRot(playerid, td, ItemsInfo[item][itemRotation][0], ItemsInfo[item][itemRotation][1], ItemsInfo[item][itemRotation][2], ItemsInfo[item][itemRotation][3]);
    PlayerTextDrawBackgroundColor(playerid, td, ItemsInfo[item][itemColor]);
    UpdateCellInventory(playerid, 4, carid, slot, td, td_text, td_text2, upper_slot);
    return ShowPlayerTD(playerid, td);
}

stock ShowInventoryTextDraw(playerid, Float:X, Float:Y)
{
	#include textdraws/inventory
    new currentVehicle = GetPlayerVehicleID(playerid);
	
	if(!IsPlayerInHisVehicle(playerid) || currentVehicle <= 0 || !IsValidVehicle(currentVehicle) || VehicleInfo[currentVehicle][vFamily] != -1)
 	{
	    PlayerTextDrawSetStringf(playerid, InvTextDraws[playerid][12], "HP: %.0f", PI[playerid][pHealth]);
	   	PlayerTextDrawSetStringf(playerid, InvTextDraws[playerid][13], "ARM: %.0f", PI[playerid][pArmour]);
		CreateInventoryAcessory(playerid, X, Y);
	}
	else
	{
		for(new i, titleName[2][32] = {"ТЕХНИЧЕСКИЕ МОДИЦИКАЦИИ", "ВИЗУАЛЬНЫЕ МОДИЦИКАЦИИ"}; i < 2; i++)
        {
            CarInvTextDraws[playerid][0 + i] = CreatePlayerTextDraw(playerid, X - 275.447037, Y + 132.70459 + (i == 1 ? 65.86911 : 0.0), FixText(titleName[i]));
            PlayerTextDrawLetterSize(playerid, CarInvTextDraws[playerid][0 + i], 0.150558, 0.752790);
            PlayerTextDrawTextSize(playerid, CarInvTextDraws[playerid][0 + i], 1280.000000, 1280.000000);
            PlayerTextDrawAlignment(playerid, CarInvTextDraws[playerid][0 + i], 1);
            PlayerTextDrawColor(playerid, CarInvTextDraws[playerid][0 + i], 0xFFFFFFFF);
            PlayerTextDrawUseBox(playerid, CarInvTextDraws[playerid][0 + i], 0);
            PlayerTextDrawBoxColor(playerid, CarInvTextDraws[playerid][0 + i], 0x80808080);
            PlayerTextDrawSetShadow(playerid, CarInvTextDraws[playerid][0 + i], 0);
            PlayerTextDrawSetOutline(playerid, CarInvTextDraws[playerid][0 + i], 0);
            PlayerTextDrawBackgroundColor(playerid, CarInvTextDraws[playerid][0 + i], 0x00000000);
            PlayerTextDrawFont(playerid, CarInvTextDraws[playerid][0 + i], 2);
            PlayerTextDrawSetProportional(playerid, CarInvTextDraws[playerid][0 + i], 1);
            PlayerTextDrawSetSelectable(playerid, CarInvTextDraws[playerid][0 + i], 0);
        }

		for(new i, improveName[4][24] = {"МОЩНОСТЬ", "УСТОЙЧИВОСТЬ", "УСКОРЕНИЕ", "МАКС. СКОРОСТЬ"}, vehicleHandlingId[] = {11, 17, 10, 9}; i < 4; i++) 
        {
            for(new idx; idx < 2; idx++)
            {
                if(idx)
                    f(global_str, 10, "%i.0", vehicleModelInfo[SearchVehicleMassiveID(GetVehicleModelEx(GetPlayerVehicleID(playerid)))][vehicleHandlingData][vehicleHandlingId[i]] + VehicleInfo[GetPlayerVehicleID(playerid)][vHandling][vehicleHandlingId[i]] + (i == 1 ? 250.0 : 0.0));

                CarInvTextDraws[playerid][2 + i * 4 + idx] = CreatePlayerTextDraw(playerid, 254.826675 + (60.480027 * idx), 150.282578 + (19.391388 * i - (i == 1 ? 0.000016 : 0.0)), !idx ? FixText(improveName[i]) : global_str);
                PlayerTextDrawLetterSize(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0.103421, 0.620524);
                PlayerTextDrawTextSize(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 1280.000000, 1280.000000);
                PlayerTextDrawAlignment(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], idx ? 3 : 1);
                PlayerTextDrawColor(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0xFFFFFFFFFFFFFFFF);
                PlayerTextDrawUseBox(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0);
                PlayerTextDrawBoxColor(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0xFFFFFFFF80808080);
                PlayerTextDrawSetShadow(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0);
                PlayerTextDrawSetOutline(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0);
                PlayerTextDrawBackgroundColor(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0x00000000);
                PlayerTextDrawFont(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 2);
                PlayerTextDrawSetProportional(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 1);
                PlayerTextDrawSetSelectable(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx], 0);

                CarInvTextDraws[playerid][2 + i * 4 + idx + 2] = CreatePlayerTextDraw(playerid, !idx ? 316.606689 : 293.624268, 158.763458 + (19.391388 * i - (i == 1 ? 0.000015 : 0.0)), "usebox");
                PlayerTextDrawLetterSize(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 0.000000, 0.319860);
                PlayerTextDrawTextSize(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 253.326675, 0.000000);
                PlayerTextDrawAlignment(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 1);
                PlayerTextDrawColor(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 0xE1E1E1FF);
                PlayerTextDrawUseBox(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 1);
                PlayerTextDrawBoxColor(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], !idx ? 0x555555FF : 0x4287C0FF);
                PlayerTextDrawSetShadow(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 2);
                PlayerTextDrawSetOutline(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 0);
                PlayerTextDrawBackgroundColor(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 0x000000FF);
                PlayerTextDrawFont(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 0);
                PlayerTextDrawSetProportional(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 1);
                PlayerTextDrawSetSelectable(playerid, CarInvTextDraws[playerid][2 + i * 4 + idx + 2], 0);
            }
        }

		for(new i, td; i < 4; i++)
		{
			for(new s; s < 5; s++)
			{
				td = s + i * 5;

				CarInvSlot[playerid][td] = CreatePlayerTextDraw(playerid, 315.094666 - 129.483994 + (26.342407 * s), 352.785706 - (td >= 10 ? 42.361145 : 108.23024) + (25.003647 * (i - (i > 1 ? 2 : 0))), "ld_spac:white");
				PlayerTextDrawLetterSize(playerid, CarInvSlot[playerid][td], 0.480000, 1.120000);
				PlayerTextDrawTextSize(playerid, CarInvSlot[playerid][td], 25.288704, 24.003502);
				PlayerTextDrawAlignment(playerid, CarInvSlot[playerid][td], 1);
				PlayerTextDrawColor(playerid, CarInvSlot[playerid][td], 0xFFFFFFFF);
				PlayerTextDrawUseBox(playerid, CarInvSlot[playerid][td], 0);
				PlayerTextDrawBoxColor(playerid, CarInvSlot[playerid][td], 0x80808080);
				PlayerTextDrawSetShadow(playerid, CarInvSlot[playerid][td], 2);
				PlayerTextDrawSetOutline(playerid, CarInvSlot[playerid][td], 0);
				PlayerTextDrawBackgroundColor(playerid, CarInvSlot[playerid][td], 0x333333FF);
				PlayerTextDrawFont(playerid, CarInvSlot[playerid][td], 5);
				PlayerTextDrawSetProportional(playerid, CarInvSlot[playerid][td], 1);
				PlayerTextDrawSetSelectable(playerid, CarInvSlot[playerid][td], 1);
				PlayerTextDrawSetPreviewModel(playerid, CarInvSlot[playerid][td], 1649);
				PlayerTextDrawSetPreviewRot(playerid, CarInvSlot[playerid][td], 0.000000, 0.000000, 90.000000, 2.000000);
			}
		}

		DestroyPlayerTD(playerid, InvTextDraws[playerid][2]);
		InvTextDraws[playerid][2] = CreatePlayerTextDraw(playerid, 190.986664, 202.956024, "ld_spac:white");
        PlayerTextDrawLetterSize(playerid, InvTextDraws[playerid][2], 0.480000, 1.120000);
        PlayerTextDrawTextSize(playerid, InvTextDraws[playerid][2], 22.848001, 21.705601);
        PlayerTextDrawAlignment(playerid, InvTextDraws[playerid][2], 1);
        PlayerTextDrawColor(playerid, InvTextDraws[playerid][2], 0xFFFFFFFFFFFFFFFF);
        PlayerTextDrawUseBox(playerid, InvTextDraws[playerid][2], 0);
        PlayerTextDrawBoxColor(playerid, InvTextDraws[playerid][2], 0xFFFFFFFF80808080);
        PlayerTextDrawSetShadow(playerid, InvTextDraws[playerid][2], 2);
        PlayerTextDrawSetOutline(playerid, InvTextDraws[playerid][2], 0);
        PlayerTextDrawBackgroundColor(playerid, InvTextDraws[playerid][2], 0x333333FF);
        PlayerTextDrawFont(playerid, InvTextDraws[playerid][2], 5);
        PlayerTextDrawSetProportional(playerid, InvTextDraws[playerid][2], 1);
        PlayerTextDrawSetSelectable(playerid, InvTextDraws[playerid][2], 1);
        PlayerTextDrawSetPreviewModel(playerid, InvTextDraws[playerid][2], 1649);
        PlayerTextDrawSetPreviewRot(playerid, InvTextDraws[playerid][2], 0.000000, 0.000000, 90.000000, 2.000000);
        ShowPlayerTD(playerid, InvTextDraws[playerid][2]);

		for(new i; i < 20; i++) 
		{
			if(i < 18)
				ShowPlayerTD(playerid, CarInvTextDraws[playerid][i]);

			UpdateCarSlotTD(playerid, CarInvSlot[playerid][i], i, CarInvText[playerid][i], CarInvLevel[playerid][i]);
		}
	}
		
	SetInventorySkin(playerid);

	for(new i; i < 8; i++)
		UpdateInventoryAcessory(playerid, i);
	
	return true;
}

stock ShowInventoryPage(playerid, Float:X, Float:Y, type = E_INVENTORY_TYPE_PLAYER)
{ 
	if(InventoryPage[playerid] != E_INVENTORY_TYPE_NONE) CancelSelectTextDraw(playerid);
	InventoryPage[playerid] = type;

	InvBorderTD[playerid][12] = CreatePlayerTextDraw(playerid, 489.033325, 118.380127, "usebox"); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][12], 0.000000, 26.970676);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][12], 319.833344, 0.000000);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][12], 1);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][12], 0xE1E1E1FF);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][12], 1);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][12], 0x111111FF);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][12], 2);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][12], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][12], 0x000000FF);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][12], 0);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][12], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][12], 0);

	InvBorderTD[playerid][11] = CreatePlayerTextDraw(playerid, 327.157349, 123.036118, FixText("ИНВЕНТАРЬ")); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][11], 0.205200, 1.231199);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][11], 1280.000000, 1280.000000);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][11], 1);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][11], 0xFFFFFFFF);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][11], 0);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][11], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][11], 0);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][11], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][11], 0x00000000);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][11], 2);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][11], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][11], 0);

	InvBorderTD[playerid][10] = CreatePlayerTextDraw(playerid, 489.033325, 141.772903, "usebox"); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][10], 0.000000, -0.052043);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][10], 319.833344, 0.000000);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][10], 1);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][10], 0xE1E1E1FF);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][10], 1);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][10], InventColor[PI[playerid][pInvColors]][1]);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][10], 2);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][10], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][10], 0x000000FF);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][10], 0);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][10], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][10], 0);

	InvBorderTD[playerid][9] = CreatePlayerTextDraw(playerid, 444.902161, 337.184692, "ld_spac:white"); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][9], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][9], 40.368805, 20.721048);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][9], 1);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][9], InventColor[PI[playerid][pInvColors]][1]);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][9], 0);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][9], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][9], 2);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][9], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][9], 0x000000FF);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][9], 4);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][9], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][9], 1);

	InvBorderTD[playerid][8] = CreatePlayerTextDraw(playerid, 465.086548, 343.401093, FixText("ЗАКРЫТЬ")); 
    PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][8], 0.138141, 0.828844);
    PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][8], 1280.000000, 1280.000000);
    PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][8], 2);
    PlayerTextDrawColor(playerid, InvBorderTD[playerid][8], 0xFFFFFFFF);
    PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][8], 0);
    PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][8], 0x80808080);
    PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][8], 0);
    PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][8], 0);
    PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][8], 0x00000000);
    PlayerTextDrawFont(playerid, InvBorderTD[playerid][8], 2);
    PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][8], 1);
    PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][8], 0);

	InvBorderTD[playerid][7] = CreatePlayerTextDraw(playerid, 471.093323, 119.958115, "LD_BEAT:CHIT"); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][7], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][7], 16.639999, 18.467981);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][7], 1);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][7], 0x111111FF);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][7], 0);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][7], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][7], 2);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][7], 0x000000FF);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][7], 4);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][7], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][7], 1);

	InvBorderTD[playerid][6] = CreatePlayerTextDraw(playerid, 479.413330, 124.575111, FixText("Р")); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][6], 0.153900, 0.923399);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][6], 1280.000000, 1280.000000);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][6], 2);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][6], 0x999999FF);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][6], 0);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][6], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][6], 0x00000000);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][6], 2);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][6], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][6], 0);

	InvBorderTD[playerid][5] = CreatePlayerTextDraw(playerid, 454.453339, 119.958115, "LD_BEAT:CHIT"); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][5], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][5], 16.639999, 18.467981);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][5], 1);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][5], 0x111111FF);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][5], 0);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][5], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][5], 2);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][5], 0x000000FF);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][5], 4);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][5], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][5], 1);

	InvBorderTD[playerid][4] = CreatePlayerTextDraw(playerid, 462.773346, 124.575005, FixText("П")); 
    PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][4], 0.153900, 0.923400);
    PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][4], 1280.000000, 1280.000000);
    PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][4], 2);
    PlayerTextDrawColor(playerid, InvBorderTD[playerid][4], 0x999999FF);
    PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][4], 0);
    PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][4], 0x80808080);
    PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][4], 0);
    PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][4], 0);
    PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][4], 0x00000000);
    PlayerTextDrawFont(playerid, InvBorderTD[playerid][4], 2);
    PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][4], 1);
    PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][4], 0);

	InvBorderTD[playerid][3] = CreatePlayerTextDraw(playerid, 437.813354, 119.958115, "LD_BEAT:CHIT"); 
	PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][3], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][3], 16.639999, 18.467981);
	PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][3], 1);
	PlayerTextDrawColor(playerid, InvBorderTD[playerid][3], 0x111111FF);
	PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][3], 0);
	PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][3], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][3], 2);
	PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][3], 0x000000FF);
	PlayerTextDrawFont(playerid, InvBorderTD[playerid][3], 4);
	PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][3], 1);
	PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][3], 1);

	InvBorderTD[playerid][2] = CreatePlayerTextDraw(playerid, 446.133362, 124.575005, FixText("Ц")); 
    PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][2], 0.153900, 0.923400);
    PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][2], 1280.000000, 1280.000000);
    PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][2], 2);
    PlayerTextDrawColor(playerid, InvBorderTD[playerid][2], 0x999999FF);
    PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][2], 0);
    PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][2], 0x80808080);
    PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][2], 0);
    PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][2], 0);
    PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][2], 0x00000000);
    PlayerTextDrawFont(playerid, InvBorderTD[playerid][2], 2);
    PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][2], 1);
    PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][2], 0);
	
	InvPageTD[playerid][0] = CreatePlayerTextDraw(playerid, 371.253357, 317.565552, "LD_BEAT:CHIT"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][0], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][0], 16.307199, 18.098621);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][0], 1);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][0], 0xBE5555FF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][0], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][0], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][0], 2);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][0], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][0], 0x000000FF);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][0], 4);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][0], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][0], 1);

	InvPageTD[playerid][1] = CreatePlayerTextDraw(playerid, 387.893372, 317.565552, "LD_BEAT:CHIT"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][1], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][1], 16.307199, 18.098621);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][1], 1);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][1], 0x444444FF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][1], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][1], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][1], 2);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][1], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][1], 0x000000FF);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][1], 4);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][1], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][1], 1);

	InvPageTD[playerid][2] = CreatePlayerTextDraw(playerid, 404.533356, 317.565552, "LD_BEAT:CHIT"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][2], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][2], 16.307199, 18.098621);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][2], 1);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][2], 0x444444FF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][2], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][2], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][2], 2);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][2], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][2], 0x000000FF);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][2], 4);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][2], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][2], 1);

	InvPageTD[playerid][3] = CreatePlayerTextDraw(playerid, 421.173340, 317.565552, "LD_BEAT:CHIT"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][3], 0.480000, 1.120000);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][3], 16.307199, 18.098621);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][3], 1);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][3], 0x444444FF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][3], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][3], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][3], 2);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][3], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][3], 0x000000FF);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][3], 4);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][3], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][3], 1);

	InvPageTD[playerid][4] = CreatePlayerTextDraw(playerid, 379.406952, 322.090210, "1"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][4], 0.150822, 0.904931);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][4], 1280.000000, 1280.000000);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][4], 2);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][4], 0xFFFFFFFF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][4], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][4], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][4], 0);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][4], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][4], 0x00000000);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][4], 2);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][4], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][4], 0);

	InvPageTD[playerid][5] = CreatePlayerTextDraw(playerid, 396.046967, 322.090210, "2"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][5], 0.150822, 0.904931);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][5], 1280.000000, 1280.000000);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][5], 2);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][5], 0xFFFFFFFF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][5], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][5], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][5], 0);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][5], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][5], 0x00000000);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][5], 2);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][5], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][5], 0);

	InvPageTD[playerid][6] = CreatePlayerTextDraw(playerid, 412.686951, 322.090210, "3"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][6], 0.150822, 0.904931);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][6], 1280.000000, 1280.000000);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][6], 2);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][6], 0xFFFFFFFF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][6], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][6], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][6], 0);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][6], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][6], 0x00000000);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][6], 2);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][6], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][6], 0);

	InvPageTD[playerid][7] = CreatePlayerTextDraw(playerid, 429.326935, 322.090210, "4"); 
	PlayerTextDrawLetterSize(playerid, InvPageTD[playerid][7], 0.150822, 0.904931);
	PlayerTextDrawTextSize(playerid, InvPageTD[playerid][7], 1280.000000, 1280.000000);
	PlayerTextDrawAlignment(playerid, InvPageTD[playerid][7], 2);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][7], 0xFFFFFFFF);
	PlayerTextDrawUseBox(playerid, InvPageTD[playerid][7], 0);
	PlayerTextDrawBoxColor(playerid, InvPageTD[playerid][7], 0x80808080);
	PlayerTextDrawSetShadow(playerid, InvPageTD[playerid][7], 0);
	PlayerTextDrawSetOutline(playerid, InvPageTD[playerid][7], 0);
	PlayerTextDrawBackgroundColor(playerid, InvPageTD[playerid][7], 0x00000000);
	PlayerTextDrawFont(playerid, InvPageTD[playerid][7], 2);
	PlayerTextDrawSetProportional(playerid, InvPageTD[playerid][7], 1);
	PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][7], 0);

	if(type == E_INVENTORY_TYPE_PLAYER) {
		InvBorderTD[playerid][13] = CreatePlayerTextDraw(playerid, 323.795776, 337.184692, "ld_spac:white"); 
		PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][13], 0.480000, 1.120000);
		PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][13], 40.368805, 20.721048);
		PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][13], 1);
		PlayerTextDrawColor(playerid, InvBorderTD[playerid][13], InventColor[PI[playerid][pInvColors]][1]);
		PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][13], 0);
		PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][13], 0x80808080);
		PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][13], 2);
		PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][13], 0);
		PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][13], 0x000000FF);
		PlayerTextDrawFont(playerid, InvBorderTD[playerid][13], 4);
		PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][13], 1);
		PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][13], 1);

		InvBorderTD[playerid][14] = CreatePlayerTextDraw(playerid, 343.980164, 343.401031, !(HouseEntered[playerid] == -1) ? FixText("ШКАФ") : (FixText("БУМАЖНИК")));  
		PlayerTextDrawLetterSize(playerid, InvBorderTD[playerid][14], 0.138140, 0.828842);
		PlayerTextDrawTextSize(playerid, InvBorderTD[playerid][14], 1280.000000, 1280.000000);
		PlayerTextDrawAlignment(playerid, InvBorderTD[playerid][14], 2);
		PlayerTextDrawColor(playerid, InvBorderTD[playerid][14], 0xFFFFFFFF);
		PlayerTextDrawUseBox(playerid, InvBorderTD[playerid][14], 0);
		PlayerTextDrawBoxColor(playerid, InvBorderTD[playerid][14], 0x80808080);
		PlayerTextDrawSetShadow(playerid, InvBorderTD[playerid][14], 0);
		PlayerTextDrawSetOutline(playerid, InvBorderTD[playerid][14], 0);
		PlayerTextDrawBackgroundColor(playerid, InvBorderTD[playerid][14], 0x00000000);
		PlayerTextDrawFont(playerid, InvBorderTD[playerid][14], 2);
		PlayerTextDrawSetProportional(playerid, InvBorderTD[playerid][14], 1);
		PlayerTextDrawSetSelectable(playerid, InvBorderTD[playerid][14], 0);

		if(HouseEntered[playerid] != -1 && HouseEntered[playerid] + 50 == GetPlayerVirtualWorld(playerid) && GetString(HouseInfo[HouseEntered[playerid]][hOwner],PN(playerid))) {
			PlayerTextDrawShow(playerid, InvBorderTD[playerid][13]);
			PlayerTextDrawShow(playerid, InvBorderTD[playerid][14]);
		}
		else if(musorka[playerid] != -1) {
			PlayerTextDrawShow(playerid, InvBorderTD[playerid][13]);
			PlayerTextDrawShow(playerid, InvBorderTD[playerid][14]);
			PlayerTextDrawSetString(playerid, InvBorderTD[playerid][14], FixText("МУСОРКА"));
		}
		else {
			PlayerTextDrawShow(playerid, InvBorderTD[playerid][13]);
			PlayerTextDrawShow(playerid, InvBorderTD[playerid][14]);
			PlayerTextDrawSetString(playerid, InvBorderTD[playerid][14], FixText("БУМАЖНИК"));
		}
	}
	
	for(new i; i < 35; i ++) 
	{
		if(i < 8) ShowPlayerTD(playerid, InvPageTD[playerid][i]);
		if(i < 13) ShowPlayerTD(playerid, InvBorderTD[playerid][i]);
		ShowPlayerTD(playerid, InvTextDraws[playerid][i]);
	}

	switch(type) {
		case E_INVENTORY_TYPE_PLAYER,E_INVENTORY_TYPE_ENCHANT_2: CreateSlotInvent(playerid, 465.101715, 127.599998);
		default: CreateSlotInvent(playerid, 323.000000 + (5.799865 * -pTemp[playerid][inventorySize][0]), 164.742859);
	}

	return SelectPage(playerid, 0);
}

stock HideInventoryPage(playerid, bool:hide = true, trade = false)
{
	if(PI[playerid][pCustomInterface][4] && !tradeopen{playerid} && !trade && !EnchantWork{playerid})
		return InventoryPage[playerid] = E_INVENTORY_TYPE_NONE;

	else
	{
		for(new i; i < 36; i++)
		{
			DestroyPlayerTD(playerid, Kletka[playerid][i]);
			DestroyPlayerTD(playerid, KletkaText[playerid][i]);
			DestroyPlayerTD(playerid, KletkaText[playerid][36 + i]);
			DestroyPlayerTD(playerid, KletkaLevel[playerid][i]);

			if(i < 8) DestroyPlayerTD(playerid, InvPageTD[playerid][i]);

			if(i < 8) 
				DestroyPlayerTD(playerid, InvItemSlot[playerid][i]),
				DestroyPlayerTD(playerid, InvColorSlot[playerid][i]), 
				DestroyPlayerTD(playerid, InvLevelSlot[playerid][i]), 
				DestroyPlayerTD(playerid, InvLevelSlot[playerid][8 + i]);

			if(i < 15) DestroyPlayerTD(playerid, InvBorderTD[playerid][i]);
		}
		EnchantWork{playerid} = false;
		if(hide) SystemTextDrawHide(playerid);
	}

	return InventoryPage[playerid] = E_INVENTORY_TYPE_NONE;
}

stock HidePage(playerid)
{
    PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][PI[playerid][pInvPage]], 1);
	PlayerTextDrawColor(playerid, InvPageTD[playerid][PI[playerid][pInvPage]], 0x333333FF);
	PlayerTextDrawHide(playerid, InvPageTD[playerid][PI[playerid][pInvPage]]);
	PlayerTextDrawShow(playerid, InvPageTD[playerid][PI[playerid][pInvPage]]);
    return PI[playerid][pInvPage] = 0;
}

stock SelectPage(playerid, id)
{
	for(new s; s < 4; s++) {
		PlayerTextDrawHide(playerid, InvPageTD[playerid][s]);
		PlayerTextDrawColor(playerid, InvPageTD[playerid][s], id == s ? (InventColor[PI[playerid][pInvColors]][1]):(((s == 4 && PI[playerid][pInvCell] > 72) || s != 4) ? 0x333333FF:0x1A1A1AFF));
		PlayerTextDrawSetSelectable(playerid, InvPageTD[playerid][s], s == 4 ? (s != id && PI[playerid][pInvCell] > 72 ? 1:0):(s == id ? 0:1));
		PlayerTextDrawShow(playerid, InvPageTD[playerid][s]);
	}
	return InventSlotUpdate(playerid, 0, 0, 1, id);
}

stock HideInvent(playerid)
{
	for(new i; i < PI[playerid][pInvCell]; i++) 
		InventSlotUse[playerid][i] = false;

	if(PI[playerid][pCustomInterface][4] && !tradeopen{playerid} && !EnchantWork{playerid})
	{
		for new i; i < 2; i++ do
			selectInventoryAccesUsed[playerid][i] = false;

		InventoryOpen{playerid} = kioskopen{playerid} = false;

		PI[playerid][pInvPage] = PI[playerid][OpenGunMenu] = timeaks[playerid] = timeskin[playerid] = 0;

		if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
			SpeedometrSetting(playerid, 1);
		
		return HideInventoryPage(playerid);
	}

	else
	{
		for(new i; i < 35; i++)
		{
			DestroyPlayerTD(playerid, InvTextDraws[playerid][i]);
			if(i < 18) DestroyPlayerTD(playerid, InventMenuTD[playerid][i]);
			if(i < 7) 
			{
				for(new j; j < 3; j++) DestroyPlayerTD(playerid, UpgradeMenuSlot[playerid][i][j]);
				DestroyPlayerTD(playerid, TDinv[playerid][i]);
			}
			if(i < 8) DestroyPlayerTD(playerid, InvItemSlot[playerid][i]), DestroyPlayerTD(playerid, InvColorSlot[playerid][i]), DestroyPlayerTD(playerid, InvLevelSlot[playerid][i]), DestroyPlayerTD(playerid, InvLevelSlot[playerid][8 + i]);
			
			if(i < 18) DestroyPlayerTD(playerid, CarInvTextDraws[playerid][i]);
			if(i < 20) DestroyPlayerTD(playerid, CarInvSlot[playerid][i]);
			if(i < 23) DestroyPlayerTD(playerid, CarInvText[playerid][i]), DestroyPlayerTD(playerid, CarInvLevel[playerid][i]);
		}
	}

	for new i; i < 2; i++ do
		selectInventoryAccesUsed[playerid][i] = false;

	InventoryOpen{playerid} = kioskopen{playerid} = false;

	PI[playerid][pInvPage] = PI[playerid][OpenGunMenu] = timeaks[playerid] = timeskin[playerid] = 0;

	if(IsPlayerInAnyVehicle(playerid) && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		SpeedometrSetting(playerid, 1);
	
 	return HideInventoryPage(playerid);
}

stock UpdateUpgradeSlot(playerid, slot, item, status = 0)
{
	if(!status && !UpgradeSlot[playerid][slot]) 
		return true;

	if(status) 
	{
		if(UpgradeSlot[playerid][slot])
			AddItem(playerid, UpgradeSlot[playerid][slot], 1);
			
		UpgradeSlot[playerid][slot] = item, DeleteItem(playerid, item, 1);
	}
	else 
	{
		AddItem(playerid, UpgradeSlot[playerid][slot], 1), UpgradeSlot[playerid][slot] = 0;
	}
	
	if(PI[playerid][OpenGunMenu]) 
		PlayerTextDrawBackgroundColor(playerid, UpgradeMenuSlot[playerid][slot][0], ItemsInfo[UpgradeSlot[playerid][slot]][itemColor]),
		PlayerTextDrawSetPreviewModel(playerid, UpgradeMenuSlot[playerid][slot][0], ItemsInfo[UpgradeSlot[playerid][slot]][itemModel]),
		PlayerTextDrawSetPreviewRot(playerid, UpgradeMenuSlot[playerid][slot][0], ItemsInfo[UpgradeSlot[playerid][slot]][itemRotation][0], ItemsInfo[UpgradeSlot[playerid][slot]][itemRotation][1], ItemsInfo[UpgradeSlot[playerid][slot]][itemRotation][2], ItemsInfo[UpgradeSlot[playerid][slot]][itemRotation][3]),
		UpdateCellInventory(playerid, UpgradeSlot[playerid][slot], 4, 0, UpgradeMenuSlot[playerid][slot][0], UpgradeMenuSlot[playerid][slot][1], UpgradeMenuSlot[playerid][slot][2], true);
	
	global_str = "";
	for(new i; i < 6; i ++)
		f(global_str, 50, "%s%d,", global_str, UpgradeSlot[playerid][i]);
	
	f(mysql_string, 300, "UPDATE `accounts` SET `UpgradeInventSlots` = '%s' WHERE `ID` = '%d'", global_str, PI[playerid][pID]);
    mysql_tquery(mysql, mysql_string);

	return PlayerPlaySound(playerid, 6801, 0.0, 0.0, 0.0);
}

forward InventoryDelayedOpen(playerid, accountid);
public InventoryDelayedOpen(playerid, accountid)
{
    if(playerid < 0 || playerid >= MAX_PLAYERS) return 0;
    InventoryOpenPending[playerid] = false;
    if(!IsPlayerConnected(playerid) || PI[playerid][pID] != accountid) return 0;
    return ShowInvent(playerid);
}

cmd:invent(playerid)
{
    if(Fishing[playerid][2]) return false;
    if(Int_GetPlayerData(playerid, "InvLastOpen") > Global_Time)
        return SCMF(playerid, COLOR_RED, "Нельзя так быстро открывать инвентарь, подождите еще %i сек.", Int_GetPlayerData(playerid, "InvLastOpen") - Global_Time);
    if(InventoryOpenPending[playerid]) return true;

    InventoryOpenPending[playerid] = true;
    SetTimerEx("InventoryDelayedOpen", 50, false, "ii", playerid, PI[playerid][pID]);
    return true;
}

stock GetBoxArray(itemid)
{
	for(new i; i < sizeof(BoxInfo_data); i++)
		if(BoxInfo_data[i][data_ItemID] == itemid) return i;

	return -1;
}

stock GetChestArray(itemid)
{
	for(new i; i < sizeof(ChestInfo_data); i++)
	    if(ChestInfo_data[i][data_ItemID] == itemid) return i;
	    
	return -1;
}

stock SetInventoryTimer(playerid, slot, time)
	return Inventory[playerid][6][slot] = Global_Time + time;

public: sendUseItem(playerid, type, itemid, td)
{
	switch(type)
	{
		case 2:
		{
	        for(new i; i < 6; i++)
	        {
				NFTMas[playerid][i] = 0;
				ContNFT[playerid][i] = 0;
				NFTCol[playerid][i] = 0;
			}

			for(new i; i <= PI[playerid][pNFTSet]; i++)
			{
				if PI[playerid][pNFTItem][i] == td *then
				{
					if PI[playerid][pNFTTime][i] *then
						return SCMF(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Время после прошлого использования ещё не прошло! Осталось %s", Convert(PI[playerid][pNFTTime][i]));

					else PI[playerid][pNFTTime][i] = 3600;
				}
			}
            
            SaveNFTconts(playerid);
            
            SetPVarInt(playerid,"GetNft",1);
            
			RandomNFTPrize(playerid, itemid);
			sendAlert(playerid, 0, "Контейнер", "Вы открыли NFT контейнер!", 3500);
		}
	}
	return true;
}

stock UseItem(playerid, td, slot_id = -1)
{
	if CallLocalFunction("@UseItem", "ddd", playerid, td, slot_id) *then
		if(slot_id != -1) UpdateCellInventory(playerid, 0, 0, slot_id); else InventSlotUpdate(playerid, td, PickInvent[playerid]);
	
	return true;
}
stock bool:RD_IsGuardCertificate(itemid)
{
    if(itemid <= 0 || itemid >= sizeof(ItemsInfo)) return false;
    return strfind(ItemsInfo[itemid][itemName], "\xd1\xe5\xf0\xf2\xe8\xf4\xe8\xea\xe0\xf2 \xee\xf5\xf0\xe0\xed\xed\xe8\xea\xe0", true) != -1;
}

public: @UseItem(playerid, td, slot_id)
{
    global_str = "";
    new slot = (slot_id == -1 ? PickInvent[playerid] : slot_id), itemid = Inventory[playerid][0][slot];

    if(RD_IsGuardCertificate(itemid))
        return RD_AddGuardFromInventorySlot(playerid, slot);

    if(RD_UseNewInventoryItem(playerid, slot, itemid))
        return true;

    if(IsAAks(itemid))
    {
        if(!IsPlayerInAnyVehicle(playerid))
            PutAcc(playerid, PickInventSlot[playerid], ItemsInfo[itemid][itemAccesotySlot], slot_id);
        return (slot_id == -1 ? InventSlotUpdate(playerid, td, PickInvent[playerid]) : UpdateCellInventory(playerid, 0, 0, slot_id));
    }
    else if(IsASkinInv(itemid))
    {
        if(!(TeamDuty{playerid} or InJob[playerid] or PI[playerid][pDemorgan]))
            ChangeInventorySkin(playerid, slot_id);
        return false;
    }
    else if(IsPlayerInAnyVehicle(playerid))
    {
        if((itemid >= 1030 && itemid <= 1071)
            or (itemid >= 7747 && itemid <= 7751)
            or IsALimitedKangaroo(itemid)
            or TextFind(ItemsInfo[itemid][itemName], "Виз. тюнинг")
            or TextFind(ItemsInfo[itemid][itemName], "Капот для ")
            or TextFind(ItemsInfo[itemid][itemName], "Спойлер для ")
            or TextFind(ItemsInfo[itemid][itemName], "Выхлоп для ")
            or itemid == 6518
            or itemid == 4125)
            return PutVehAcc(playerid, GetPlayerVehicleID(playerid), PickInventSlot[playerid]);
    }
    else if(!ItemsInfo[itemid][itemUseable]
        && !TextFind(ItemsInfo[itemid][itemName], "Модифицированный прицел")
        && !TextFind(ItemsInfo[itemid][itemName], "Увеличенный магазин")
        && !TextFind(ItemsInfo[itemid][itemName], "Нашивка"))
        return SCM(playerid, COLOR_RED, "[Ошибка]{ffffff} Данный предмет нельзя использовать!");

    switch(itemid)
    {
        case VIRGIN_MOON_ITEM_ID:
        {
            static const shadow_factions[] = {11, 12, 13, 14, 15, 25};
            new faction_id, shadow_level, faction_name[32], message[256];
            if(GetInvSet(playerid) >= PI[playerid][pInvCell] && Inventory[playerid][1][slot] > 1)
                return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}инв фулл заполнен");

            faction_id = shadow_factions[random(sizeof(shadow_factions))];
            shadow_level = 1 + random(SHADOW_MOON_MAX_LEVEL);
            ClearItem(playerid, slot, 1);
            AddItem(playerid, SHADOW_MOON_ITEM_ID, 1, 0, faction_id, shadow_level, 100);

            ShadowMoon_GetFactionName(faction_id, faction_name, sizeof(faction_name));
            format(message, sizeof(message), "[Информация] {FFFFFF}Вы получили Shadow Moon! Фракция: {FDCF28}%s {FFFFFF}| Улучшение: {FDCF28}%d/9", faction_name, shadow_level);
            SCM(playerid, COLOR_VALIK, message);
            return true;
        }

        case 7216 .. 7218:
        {
            HideInvent(playerid);
            SetTimerEx("sendUseItem", 500, false, "iiii", playerid, 2, itemid, slot);
        }

        case 8 .. 10:
        {
            new prize_amount[32];
            hidePlayerHud(playerid);
            cursorPlayer(playerid, 0, true);
            dialog_player[playerid][D_Custom] = 1;
            executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', `[\"CrateRoulette\"]`);");

            format(global_str, sizeof(global_str), "window.executeEvent('event.crate.roulette.initialize', `[{\"name\":\"%s\",\"sysName\":\"%i\",\"items\":[]}]`);", ItemsInfo[itemid][itemName], itemid);
            executeEvent(playerid, 1, global_str);

            for(new i; i < sizeof(PrizeInfo_Data); i++)
            {
                if(PrizeInfo_Data[i][data_UseItemID] != itemid)
                    continue;

                if(PrizeInfo_Data[i][data_Amount][1] == -1)
                    format(prize_amount, sizeof(prize_amount), "%d", PrizeInfo_Data[i][data_Amount][0]);
                else
                    format(prize_amount, sizeof(prize_amount), "%d-%d", PrizeInfo_Data[i][data_Amount][0], PrizeInfo_Data[i][data_Amount][1]);

                format(global_str, sizeof(global_str), "window.executeEvent('event.crate.roulette.addPrizes', `[ {\"name\":\"%s\",\"data\":\"%s шт\",\"sysName\":\"crate\",\"rarity\":%i,\"url\":\"%i.png\",\"description\":\"%s\"}]`);", PrizeInfo_Data[i][data_Named], prize_amount, PrizeInfo_Data[i][data_Rarity], PrizeInfo_Data[i][data_Give] == -1 ? 50049 : PrizeInfo_Data[i][data_Give], PrizeInfo_Data[i][data_Named]);
                executeEvent(playerid, 0, global_str);
            }

            executeEvent(playerid, 0, "window.executeEvent('event.crate.roulette.finishInitialize', '[ null ]');");
            executeEvent(playerid, 0, "window.executeEvent('event.status.roulette.OpenAnimation', `[0]`);");
            pTemp[playerid][tRouletteID] = itemid;
        }

        case 7892, 7191, 7806, 7192, 7190, 7955:
        {
            for(new i; i < sizeof(CaseInfo); i++)
            {
                if(itemid != CaseInfo[i][CaseIDItem])
                    continue;
                playerCaseViewer(playerid, CaseInfo[i][CaseID]);
                break;
            }
        }

        case 203 .. 212:
        {
            SetFullness(playerid, 100);
            ApplyAnimationEx(playerid, "FOOD", "EAT_Burger", 4.1, 0, 0, 0, 0, 0, 1);
            SCM(playerid, COLOR_VALIK, "[Информация] {FFFFFF}Вы немного перекусили. Посмотреть состояние голода можно {FFFFFF}/satiety");
            return DeleteItem(playerid, itemid);
        }

        case 7352: return playerFreeRoulette(playerid);

        case 133:
        {
            new car, Float:X, Float:Y, Float:Z, Float:A;
            if(GetPlayerState(playerid) != 2)
                return SCM(playerid, COLOR_RED, "[Ошибка]{FFFFFF} Вы должны быть на водительском месте.");
            car = GetPlayerVehicleID(playerid);
            GetVehiclePos(car, X, Y, Z);
            GetVehicleZAngle(car, A);
            SetVehiclePos(car, X, Y, Z + 1.0);
            SetVehicleZAngle(car, A);
            SCM(playerid, COLOR_VALIK, "Вы использовали домкрат.");
            return DeleteItem(playerid, 133);
        }

        case 3660:
        {
            new amount = GetCount(playerid, 3660);
            GiveMoney(playerid, amount);
            DeleteItem(playerid, 3660, amount);
        }

        case 2: return callcmd::usedrugs(playerid, "");
        case 18: return eatcheeps(playerid);
        case 16: callcmd::sprunk(playerid);
        case 11: callcmd::beer(playerid);
        case 7: callcmd::mask(playerid, "");
        case 19: callcmd::fillcar(playerid);
        case 4: callcmd::usemed(playerid, "");
        case 5: callcmd::repcar(playerid);
        case 14: return fuction_UsePlayerItemArmour(playerid, false);
        case 168: callcmd::break(playerid, "");
        case 170: callcmd::killme(playerid, "");
        case 165: callcmd::smoke(playerid, "");
        case 167: return SPD(playerid, 2392, 1, "", "{FFFFFF}Введите ID {FBAD2F}игрока{FFFFFF}, у которого хотите узнать номер.", "Принять", "Отмена");
        case 172: return SPD(playerid, 2393, 1, "Введите цвет", "{FFFFFF}Введите цвет 1 и цвет 2 через запятую\n{9ACD32}- Пример: {0AD6FF}132,132", "Далее", "Отмена");

        case 26:
        {
            new roulette_one[] = {8, 9, 10}, id;
            if(!GetPlayerLauncher(playerid))
            {
                format(global_str, sizeof(global_str), "{ff0000}К сожалению сундук сейчас открыть не получится.\n\n{ffffff}Для того чтобы открывать сундук с {FFF473}Рулетками{FFFFFF}, необходимо\nскачать и зайти в игру через {FFF473}ЛАУНЧЕР Rodina GAMES или Rodina-mobile{FFFFFF}!\nДля загрузки приложения перейдите на сайт: {5E6EFF}%s{ffffff}!\n\n\nОписание:\n{cccccc}Выдается при регистрации на сервере.\nНельзя продать, выкинуть, обменять.\nМожно открывать каждые 2 часа игры в онлайне. \nПри открытии вы можете получить золотую или серебряную\nили бронзовую рулетки, которые можно крутить прямо в игре.", Setting_Server[3]);
                return SPD(playerid, 0, DIALOG_STYLE_MSGBOX, "", global_str, "Принять", "");
            }

            if(Inventory[playerid][6][slot])
                return SCM(playerid, COLOR_OLDRED, "[Ошибка] {FFFFFF}Время после прошлого использования ещё не прошло!");
            if(GetInvSet(playerid) >= PI[playerid][pInvCell])
                return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас не хватает места в инвентаре!");
            if(PI[playerid][pLevel] <= 2)
                return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Открывать этот сундук можно только с 3 уровня!");

            SetInventoryTimer(playerid, slot, 7200);
            id = roulette_one[random(sizeof(roulette_one))];
            format(global_str, sizeof(global_str), "[Информация] {ffffff}Вы использовали сундук с рулетками и получили %s рулетку!", id == 8 ? "бронзовую" : id == 9 ? "серебряную" : "золотую");
            SCM(playerid, COLOR_VALIK, global_str);
            AddItem(playerid, id);
            SaveInventory(playerid);
            return InventSlotUpdate(playerid, PickInventSlot[playerid], PickInventSlot[playerid]);
        }

        case 4798, 4965 .. 4986:
        {
            callcmd::phone(playerid);
        }

        case 1024, 233, 688, 689, 691, 681, 4188, 682, 683, 684, 685, 686:
        {
            SPD(playerid, 12219, DIALOG_STYLE_INPUT, "", "{FFFFFF}Введите количество, которое хотите использовать", "Принять", "Отмена");
            return false;
        }

        case 959:
        {
            new telephone;
            if(Inventory[playerid][3][slot] != 0)
                return false;
            if(Int_GetPlayerData(playerid, "itemtime") > Global_Time)
                return false;

            ClearItem(playerid, slot, 1);
            SetPVarInt(playerid, "itemtime", Global_Time + 5);
            telephone = randomF(100000, 999999);
            AddItem(playerid, 959, 1, 0, telephone);
            return false;
        }

        case 3206:
        {
            new hId = HouseEntered[playerid], type = -1;
            if(hId == -1 or !GetString(PlayerName[playerid], HouseInfo[hId][hOwner]))
                return SCM(playerid, COLOR_RED, "[Ошибка]{FFFFFF} Вы должны находиться в собственном подвале для улучшения!");

            for(new i; i < sizeof(MiningBTCPos); i++)
            {
                if(IsPlayerInRangeOfPoint(playerid, 1.5, MiningBTCPos[i][0], MiningBTCPos[i][1], MiningBTCPos[i][2]))
                    type = i;
            }

            spdList(playerid, 0, slot);
            spdList(playerid, 1, type);

            if(type == -1)
            {
                if(!IsPlayerInRangeOfPoint(playerid, 2.0, 941.4161, -850.7689, 1701.0137))
                    return SCM(playerid, COLOR_RED, "[Ошибка]{FFFFFF} Вы должны находиться у стола улучшения/стойки для установки видеокарт в подвале с вентиляцией!");

                format(global_str, sizeof(global_str), "{FFFF00}Сейчас уровень производительности видеокарты: %d из 10.\n{FFFF00}За один час работы майнит: %f AZ-RUB.\n\n{FFFFFF}Чем больше уровень производительности, тем больше криптовалюты может намайнить видеокарта.\nЧтобы её улучшить до следующего уровня, необходима смазка для видеокарты,\nеё можно скрафтить в подвале дома или купить на центральном рынке.\n\n{cccccc}Шанс вероятности улучшения видеокарты:\nНа 1-м уровне - 90%%\nНа 2-м уровне - 80%%\nНа 3-м уровне - 70%%\nНа 4-м уровне- 50%%\nНа 5-м уровне - 40%%\nНа 6-м уровне - 30%%\nНа 7-м уровне - 20%%\nНа 8-м уровне - 10%%\nНа 9-м уровне - 5%%\n\n{FFFFFF}Чтобы её улучшить до следующего уровня, необходима смазка для видеокарты,\nеё можно скрафтить в подвале дома или купить на центральном рынке.\n\nВы хотите улучшить выбранную видеокарту?", Inventory[playerid][3][PickInvent[playerid]], GetMiningBTC(Inventory[playerid][3][PickInvent[playerid]]));
                return SPD(playerid, 25031, DIALOG_STYLE_MSGBOX, "Улучшение видеокарты", global_str, "Улучшить", "Закрыть");
            }
            else
            {
                global_str = "";
                for(new count = 0 + 4 * type; count < (0 + 4 * (type + 1)); count++)
                {
                    format(mysql_string, sizeof(mysql_string), !MiningBTC[hId][count][card_level] ? "{ffffff}Полка %d | Свободна\n" : "{cccccc}Полка %d | Занята\n", count - 4 * type + 1);
                    strcat(global_str, mysql_string);
                }
                return SPD(playerid, 25032, DIALOG_STYLE_LIST, "На какую полку установить видеокарту?", global_str, "Выбрать", "Закрыть");
            }
        }

        case 5131:
        {
            new is_forever = (Inventory[playerid][4][slot] == 1);
            if(PI[playerid][pAddVIP] == FOREVER)
                return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас уже есть вечный ADD VIP.");
            if(is_forever)
                PI[playerid][pAddVIP] = FOREVER;
            else
                PI[playerid][pAddVIP] += Global_Time + 3600 * 24 * 30;
            UpdatePlayerDataInt(playerid, "AddVIP", PI[playerid][pAddVIP]);
            DeleteItem(playerid, itemid);
            format(global_str, sizeof(global_str), "Вы активировали сертификат дополнения VIP %s.", is_forever ? "навсегда" : "на 30 дней");
            SCM(playerid, 0x42B02CFF, global_str);
            return true;
        }

        default:
        {
            for(new i; i < sizeof(_personVehicle); i++)
            {
                if(itemid != _personVehicle[i])
                    continue;

                if(GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0)
                    return sendAlert(playerid, 2, "Ошибка", "Здесь нельзя создать транспорт!", 4000);

                if(!_usePerson[playerid][1])
                {
                    HideInvent(playerid);
                    switch(GetPlayerLauncher(playerid))
                    {
                        case 1:
                        {
                            _usePerson[playerid][0] = 10;
                            _usePerson[playerid][1] = ItemsInfo[itemid][itemModel];
                            SendPlayerJsonEvent(playerid);
                        }
                        case 2:
                        {
                            givePersonVehicle(playerid, ItemsInfo[itemid][itemModel]);
                        }
                    }
                }
                else
                {
                    personDestroy(playerid);
                }
                return true;
            }

            if(IsACarInv(ItemsInfo[itemid][itemModel]))
            {
                new ID = slot,
                    IDS = Inventory[playerid][0][slot],
                    car_model,
                    car,
                    car_rarity,
                    car_log_text[256];

                if(!IsPlayerInAutoBazar(playerid))
                    return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Активировать сертификат можно только на автобазаре!");
                if(!IsValidPassport(playerid))
                    return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас нет паспорта, получить его можно в мэрии");
                if(!IsValidNumberCars(playerid))
                    return SCM(playerid, COLOR_GREY, "[Ошибка] {FFFFFF}Ваш уровень VIP недостаточно высок чтобы иметь столько авто!");
                if(CountVehicles() > 1998)
                    return SCM(playerid, -1, "Сейчас это сделать невозможно, на сервере слишком много машин!");

                car_model = (itemid == 4581) ? vehicleModelInfo[random(sizeof(vehicleModelInfo))][vehicleModel] : ItemsInfo[IDS][itemModel];
                car = AddOwnableCar(playerid, car_model, PN(playerid));

                if(car == -1)
                    return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}Не удалось создать транспорт!");

                CarInfo[car][cKeyIN] = 1;
                car_rarity = VehicleRarity_AssignRandomClass(car);
                Inventory[playerid][0][ID] = 0;
                Inventory[playerid][1][ID] = 0;
                PutPlayerInVehicle(playerid, OwnableCar[car], 0);

                format(global_str, sizeof(global_str),
                    (TextFind(ItemsInfo[IDS][itemName], "(Launch)") && itemid != 4581)
                        ? "\n\n{FFFFFF}Поздравляем с получением:{73B461} автомобиля %s в комплектации Launch.{FFFFFF}\n{FFFFFF}Приятной игры на %s"
                        : "\n\n{FFFFFF}Поздравляем с получением: {98FF98}автомобиля %s.\n{FFFFFF}Приятной игры на %s",
                    ItemsInfo[IDS][itemName],
                    Setting_Server[3]
                );
                SPD(playerid, 0, 0, "", global_str, "Спасибо", "");

                if(itemid == 4581)
                {
                    format(global_str, sizeof(global_str), "%s испытал удачу при использовании 'Запечатанный сертификат на транспорт' и выиграл транспорт: %s", PN(playerid), GetVehicleName(car_model, true));
                    SendClientMessageToAll(COLOR_GREEN, global_str);
                }

                SCM(playerid, COLOR_VALIK, "[Подсказка]{ffffff} Транспорт создан, не забывайте о /park для парковки транспорта.");

                if(itemid == 4581)
                    format(car_log_text, sizeof(car_log_text), "запечатанный сертификат на авто");
                else
                    format(car_log_text, sizeof(car_log_text), "сертификат на автомобиль <a href=../pages/carlog.php?id=%d>%s(%d)</a>", ItemsInfo[IDS][itemModel], ItemsInfo[IDS][itemName], ItemsInfo[IDS][itemModel]);

                for(new i; i < 2; i++)
                {
                    format(global_str, sizeof(global_str), "<a href=..%s%s>%s</a> активировал %s", !i ? "/pages/user?name=" : "/player/search?query=", PN(playerid), PN(playerid), car_log_text);
                    aml(global_str, i, PlayerIp[playerid]);
                }

                VehicleRarity_ShowCertificate(playerid, car_model, car_rarity);
            }
            else if(TextFind(ItemsInfo[itemid][itemName], "Объект") or itemid == 5821)
            {
                return CreateEditBH_object(playerid, itemid, GetPlayerInterior(playerid) + GetPlayerVirtualWorld(playerid));
            }
            else if(IsABoxInv(itemid))
            {
                new amount = 1, prizeid, array_id = GetBoxArray(itemid);

                if(itemid == 5051 || itemid == 3033 || itemid == 1)
                {
                    AddItem(playerid, BoxInfo_data[random(sizeof(BoxInfo_data))][data_ItemID], 1);
                    return DeleteItem(playerid, itemid);
                }

                if(ServerBoxOpen_count[array_id] == (200 + random(30)))
                {
                    prizeid = BoxInfo_data[array_id][data_Items][random(BoxInfo_data[array_id][data_CountPrize])];
                    format(global_str, sizeof(global_str), "%s испытал удачу при открытии '%s' и выиграл %s: %s", PN(playerid), ItemsInfo[itemid][itemName], IsAAks(prizeid) ? "аксессуар" : IsASkinInv(prizeid) ? "скин" : "автомобиль", ItemsInfo[prizeid][itemName]);
                    SendClientMessageToAll(COLOR_GREEN, global_str);
                    ServerBoxOpen_count[array_id] = 0;
                    if(BoxInfo_data[array_id][data_Type] == 1)
                        BoxInfo_data[array_id][data_AmountRareFalls]--;
                }
                else
                {
                    switch(random(1000))
                    {
                        case 0 .. 200: { prizeid = -1; amount = 1 + random(200000); }
                        case 201 .. 400: { prizeid = -2; amount = 1 + random(30); }
                        case 401 .. 450: { prizeid = 9; amount = 1 + random(14); }
                        case 551 .. 600: { prizeid = 10; amount = 1 + random(5); }
                        case 601 .. 650: { prizeid = 964; amount = 1 + random(5); }
                        case 751 .. 800: { prizeid = 5; amount = 1 + random(7); }
                        case 801 .. 951: { prizeid = 5245; amount = 1 + random(6); }
                        case 952 .. 971: { prizeid = 658; amount = 1 + random(8); }
                        case 972 .. 981: { prizeid = 659; amount = 1 + random(7); }
                        case 982 .. 1000: { prizeid = 3; amount = 1 + random(50); }
                    }
                }

                if(prizeid == -1)
                {
                    GiveMoney(playerid, amount, "приз с бокса.");
                    format(global_str, sizeof(global_str), "[Информация]{FFFFFF} Вам начислено %s руб", convert_money(amount, ","));
                    SCM(playerid, COLOR_VALIK, global_str);
                }
                else if(prizeid == -2)
                {
                    PI[playerid][pExp] += amount;
                    CheckNextLevel(playerid);
                    format(global_str, sizeof(global_str), "[Информация]{FFFFFF} Вам начислено %d очков опыта.", amount);
                    SCM(playerid, COLOR_VALIK, global_str);
                }
                else if(prizeid > 0)
                {
                    AddItem(playerid, prizeid, amount, 0, 0, 0, 0, 0);
                    format(global_str, sizeof(global_str), "Вы использовали {cccccc}'%s'{FFD700}! Ваш приз: {cccccc}%s (количество: %d шт.)", ItemsInfo[itemid][itemName], ItemsInfo[prizeid][itemName], amount);
                    SCM(playerid, COLOR_GOLD, global_str);
                }

                DeleteItem(playerid, itemid);
                ServerBoxOpen_count[array_id]++;
                return false;
            }
        }
    }

    PI[playerid][OpenGunMenu] = 0;
    closeuse(playerid);
    return false;
}
stock givePersonVehicle(playerid, modelid)
{
	new Float:X, Float:Y, Float:Z, Float:A;

	GetPlayerPos(playerid, X, Y, Z);
	GetPlayerFacingAngle(playerid, A);

	_usePerson[playerid][1] = J_AddStaticVehicleEx(modelid, X, Y, Z, A, random(127), random(127));
	PutPlayerInVehicle(playerid, _usePerson[playerid][1], 0);
	return true;
}

stock personDestroy(playerid)
{
	if(_usePerson[playerid][1] > 0 && _usePerson[playerid][1] < MAX_VEHICLES)
		DestroyVehicleEx(_usePerson[playerid][1]);

	_usePerson[playerid][0] = _usePerson[playerid][1] = 0;
	
	return true;
}
stock ShadowMoon_GetFactionName(faction_id, output[], output_size)
{
    switch(faction_id)
    {
        case 11: format(output, output_size, "GROVE");
        case 12: format(output, output_size, "VAGOS");
        case 13: format(output, output_size, "BALLAS");
        case 14: format(output, output_size, "AZTECAS");
        case 15: format(output, output_size, "RIFA");
        case 25: format(output, output_size, "WOLFS");
        default: format(output, output_size, "Неизвестная");
    }
    return 1;
}

stock GetAccessoryItemPos(item, type = 0)
	return type ? ItemsInfo[item][itemAccesotySlot]+1 : ItemsInfo[item][itemAccesotySlot];

stock getItemInfoArend(playerid, slot)
{
	new ID = Int_GetPlayerData(playerid, "KIOSK_AREA");
	new item;

	item = Kiosk[ID][kItems][slot];

	PickInvent[playerid] = slot;

	SetPVarInt(playerid, "ID_SLOT", slot);

	new item_story = GetItemStory(item);
	static const itemHeadline[][] = {"{ffffff}Предмет", "{FDCF28}Легендарный аксессуар", "{ffffff}Легендарный аксессуар", "{ffffff}Аксессуар", "{FFD700}Легендарный аксессуар"};

	if(ItemStory[item_story][itemStory_headLineId] != INVALID_DATA_ID) f(mysql_string, 32, "%s: ", itemHeadline[ItemStory[item_story][itemStory_headLineId]]);
	else mysql_string = "";

	if(item == SHADOW_MOON_ITEM_ID)
	{
		new faction_name[32];
		
		ShadowMoon_GetFactionName(
			Kiosk[ID][kItemsNashivka][slot],
			faction_name,
			sizeof(faction_name)
		);
		
		f(global_str, sizeof(global_str),
			"{FDCF28}Shadow Moon\n{FFFFFF}Фракция: {FDCF28}%s",
			faction_name
		);
	}
	else
	{
		f(global_str, sizeof(global_str),
			"%s{%x}%s\n%s",
			mysql_string,
			ItemStory[item_story][itemNameColored],
			ItemsInfo[item][itemName],
			ItemStory[item_story][itemStory]
		);
	}

	if(item == SHADOW_MOON_ITEM_ID || IsAAks(item) || IsASkinInv(item)) {
		AddAccessoryDefaultBuffData(playerid, -1, -1, slot, 1, global_str);
		AddAccessoryUpgradeData(playerid, -1, -1, slot, 1, global_str);
	}

	strcat(global_str, (str_f("\n\n{FFFFFF}На момент последнего рестарта предметов на сервере: {3CE564}%d%s", ItemsInfo[item][itemServerCount] >= 10000 ? 10000 : ItemsInfo[item][itemServerCount], ItemsInfo[item][itemServerCount] >= 10000 ? "+" : "")));
	f(global_str, sizeof(global_str), "%s{FFD700}%s{FFFFFF}\n\nЦена аренды: {00FFFF}%d BTC за 1 час\n{FFFFFF}Можно арендовать от {00FFFF}%d {FFFFFF}до {00FFFF}%d {FFFFFF}часов.\n\n%s", global_str, !Kiosk[ID][kRazbor][slot] ? "":(str_f("\n* У данного аксессуара применены характеристики предмета %s", ItemsInfo[Kiosk[ID][kRazbor][slot]][itemName])), Kiosk[ID][kItemSell][slot], Kiosk[ID][kTimes][slot], Kiosk[ID][kTimesLast][slot], GetString(BizData[Kiosk[ID][KBizID]][bOwner], PN(playerid)) ? "Вы действительно хотите забрать данный аксессуар из киоска?":"Укажите количество часов, на которое хотите арендовать аксессуар.");

	PlayerPlaySound(playerid, 6801, 0.0, 0.0, 0.0);

	if(GetString(BizData[Kiosk[ID][KBizID]][bOwner], PN(playerid))) return SPD(playerid, 24637, 0, "Информация о предмете", global_str, "Далее", "Отмена");
	else return SPD(playerid, 24637, DIALOG_STYLE_INPUT, "Информация о предмете", global_str, "Далее", "Отмена");
}

stock GetColorItemProc(level)
{
	new str[8];

	switch level do
	{
		case 60..100: str = "73B461";
		case 26..59: str = "BBB791";
		case 0..25: str = "B08A87";
	}

	return str;
}

stock GetItemColorName(itemid)
{
	static c_name[30];
	switch ItemsInfo[itemid][itemColor] do
	{
	    case 0xFFCC2426: c_name = "{CC2426}Красный";
	    case 0xFFCC7824: c_name = "{CC7824}Темно-Оранжевый";
	    case 0xFFE6BC1E: c_name = "{E6BC1E}Оранжевый";
	    case 0xFFD5D73C: c_name = "{D5D73C}Желтый";
	    case 0xFF3CD740: c_name = "{3CD740}Зелёный";
	    case 0xFF3CD7D7: c_name = "{3CD7D7}Голубой";
	    case 0xFF3C3ED7: c_name = "{3C3ED7}Синий";
	    case 0xFFD73CD4: c_name = "{D73CD4}Фиолетовый";
	    case 0xFFD73C7E: c_name = "{D73C7E}Малиновый";
		default: c_name = "Отсутствует";
	}
	return c_name;
}

stock GetPlayerEnchantAcsCount(playerid)
{
    new count;

    for(new i; i < 6; i++) 
		count += AksSlot[playerid][1][i];

    return count;
}
stock GetItemInfo(playerid, cell_type, slot, bool:other = false, id = -1)
{
    new item, enchant, stripe;
    new item_story;
    new faction_name[32];
    new temp_info[512];
    new color[8] = "FDCF28";

    switch(cell_type)
    {
        case 0:
        {
            item = Inventory[id != -1 ? id : playerid][0][slot];
            stripe = Inventory[id != -1 ? id : playerid][3][slot];
            enchant = Inventory[id != -1 ? id : playerid][4][slot];
        }
        case 1:
        {
            item = AksSlot[playerid][0][slot];
            enchant = AksSlot[playerid][1][slot];
            stripe = AksSlot[playerid][4][slot];
        }
        case 6:
        {
            item = CentralMarketItems[id][pTemp[playerid][pCentralMarketSelectId]][1][slot];
            stripe = Inventory[CentralMarket[id][crOwnedId]][3][CentralMarketItems[id][pTemp[playerid][pCentralMarketSelectId]][0][slot]];
            enchant = Inventory[CentralMarket[id][crOwnedId]][4][CentralMarketItems[id][pTemp[playerid][pCentralMarketSelectId]][0][slot]];
        }
        case 9:
        {
            item = ShopInfo[id][sItem][slot];
        }
        default:
        {
            item = id;
        }
    }

    SetPVarInt(playerid, "ID_SLOT", slot);
    if(item < 0 || item >= sizeof(ItemsInfo)) return 0;

    global_str[0] = EOS;
    mysql_string[0] = EOS;

    item_story = GetItemStory(item);

    static const itemHeadline[][] =
    {
        "{ffffff}Предмет",
        "{FDCF28}Легендарный аксессуар",
        "{ffffff}Легендарный аксессуар",
        "{ffffff}Аксессуар",
        "{FFD700}Легендарный аксессуар"
    };

    if(ItemStory[item_story][itemStory_headLineId] != INVALID_DATA_ID)
    {
        format(mysql_string, sizeof(mysql_string), "%s: ",
            itemHeadline[ItemStory[item_story][itemStory_headLineId]]);
    }
    else
    {
        mysql_string[0] = EOS;
    }

    if(item < 0 || item >= sizeof(ItemsInfo)) return 0;

    if(item == 762)
    {
        new numberOwner = id != -1 ? id : playerid;
        new numberSlot = slot;
        new numberCountry = stripe;
        static const numberTypes[][] = {"KZ", "RUS", "UA", "BYA"};

        if(cell_type == 6)
        {
            numberOwner = CentralMarket[id][crOwnedId];
            numberSlot = CentralMarketItems[id][pTemp[playerid][pCentralMarketSelectId]][0][slot];
        }
        if(numberOwner < 0 || numberOwner >= MAX_PLAYERS || numberSlot < 0 || numberSlot >= InventoryMaxSlot)
            return SCM(playerid, COLOR_RED, "[Ошибка] Не удалось получить данные номерного знака.");
        if(numberCountry < 0 || numberCountry > 3) numberCountry = 1;

        format(mysql_string, sizeof(mysql_string), ItemStory[2][itemStory],
            InventoryNumber[numberOwner][0][numberSlot],
            countryNumber[numberCountry],
            InventoryNumber[numberOwner][1][numberSlot]);

        format(temp_info, sizeof(temp_info), "{%s}%s{%s}%s",
            IsASkinInv(item) ? "FDCF28" : "FFFFFF",
            IsASkinInv(item) ? "Одежда: " : IsAAks(item) ? "Аксессуар: " : IsACarInv(item) ? "Сертификат " : "Предмет: ",
            color, ItemsInfo[item][itemName]);
        strcat(global_str, temp_info);
        format(temp_info, sizeof(temp_info), "\n%s\n", mysql_string);
        strcat(global_str, temp_info);
    }
    else if(IsABoxInv(item))
    {
        get_str = "";

        strcat(get_str,
            "\n{ffffff}При открытии этого ящика помимо основных предметов,\nможно получить {FDCF28}супер-редкие {ffffff}предметы, такие как:\n{cccccc}");

        for(new i; i < sizeof(BoxInfo_data); i++)
        {
            if(BoxInfo_data[i][data_ItemID] == item)
            {
                for(new j; j < 75; j++)
                {
                    if(BoxInfo_data[i][data_Items][j] > 0)
                    {
                        format(temp_info, sizeof(temp_info), "\n- %s",
                            ItemsInfo[BoxInfo_data[i][data_Items][j]][itemName]);
                        strcat(get_str, temp_info);
                    }
                }
                break;
            }
        }

        strcat(get_str,
            "\n\n{ffffff}Такой сундук можно приобрести в {FDCF28}донат-магазине,\n{ffffff}или у игроков на центральном рынке. Так же получить в магазине аксессуаров.\n{ffffff}Можно использовать, передавать и продавать.");

        format(global_str, sizeof(global_str), "%s{FF332C}%s%s\n%s",
            mysql_string,
            ItemsInfo[item][itemName],
            global_str,
            get_str);
    }
    else if(item == SHADOW_MOON_ITEM_ID)
    {
        ShadowMoon_GetFactionName(stripe, faction_name, sizeof(faction_name));

        format(global_str, sizeof(global_str),
            "{FDCF28}Shadow Moon\n{FFFFFF}Фракция: {FDCF28}%s\n{FFFFFF}Уровень улучшения: {FDCF28}%d/9",
            faction_name,
            enchant
        );
    }
    else if(item == VIRGIN_MOON_ITEM_ID)
    {
        format(global_str, sizeof(global_str),
            "{FDCF28}VIRGIN Moon\n{FFFFFF}Используйте предмет, чтобы получить случайную вариацию Shadow Moon.\nУровень улучшения: от 1/9 до 9/9.\nВ одной ячейке может находиться до 200 шт.");
    }
    else
    {
        format(global_str, sizeof(global_str), "%s{%x}%s\n%s",
            mysql_string,
            ItemStory[item_story][itemNameColored],
            ItemsInfo[item][itemName],
            ItemStory[item_story][itemStory]);
    }

    format(temp_info, sizeof(temp_info),
        "\n\n{FFFFFF}На момент последнего рестарта предметов на сервере: {3CE564}%d%s",
        ItemsInfo[item][itemServerCount] >= 10000 ? 10000 : ItemsInfo[item][itemServerCount],
        ItemsInfo[item][itemServerCount] >= 10000 ? "+" : ""
    );
    strcat(global_str, temp_info);

    format(temp_info, sizeof(temp_info),
        "\n\n%s продать игрокам на центральном рынке (Телефон - GPS - Торговля - Центральный рынок)",
        !ItemsInfo[item][itemTradeable] ? "{64DB55}Нельзя" : "{64DB55}Можно"
    );
    strcat(global_str, temp_info);

    format(temp_info, sizeof(temp_info),
        "\n%s выбросить в уличную мусорку (Телефон - GPS - Поиск - Ближайшая мусорка)",
        !ItemsInfo[item][itemDroppable] ? "{64DB55}Нельзя" : "{64DB55}Можно"
    );
    strcat(global_str, temp_info);

    if(kioskopen{playerid})
    {
        strcat(global_str,
            "\n\n{00FFFF}Если вы хотите добавить этот предмет в киоск\nдля сдачи в аренду, тогда нажмите кнопку 'Далее'");
    }

    PlayerPlaySound(playerid, 6801, 0.0, 0.0, 0.0);

    if(kioskopen{playerid})
    {
        return SPD(playerid, 24634, 0, "Информация о предмете", global_str, "Далее", "Отмена");
    }

    return SPD(playerid, 0, 0, "Информация о предмете", global_str, "Выход", "");
}
stock AddAccessoryDefaultBuffData(playerid, id_1, cell_type, item_slot, type_invent, string[], len = sizeof(string))
{      
	new count[2], buff, item_id;

	if(!type_invent)
	{
		switch(cell_type)
		{
			case 0: item_id = Inventory[id_1 != -1 ? id_1 : playerid][0][item_slot];
			case 1: item_id = AksSlot[playerid][0][item_slot];
			case 6: item_id = CentralMarketItems[id_1][pTemp[playerid][pCentralMarketSelectId]][1][item_slot];
			default: item_id = id_1;
		}
	}
	else {
		new ID = Int_GetPlayerData(playerid, "KIOSK_AREA");
		item_id = Kiosk[ID][kItems][item_slot];	
	}

	for(new id; id < 2; id++)
	{
		count[id] = buff = 0;

		for(new i; i < 10; i++)
		{
            buff = GetItemBuff(item_id, i, id);

			if(buff <= 0)
				continue;

			if(!id) 
            {
                f(string, len, "\
                    %s%s\n\
                    {ffffff}— %s", string, !count[id] ? "\n\n{ff6666}Данный предмет имеет следующие характеристики по-умолчанию:" : "", (f(mysql_string, 128, accessoryBuff_name[0][i], buff), mysql_string)), count[id]++;
            }

			else f(string, len, "\
                %s%s\n\
                {ffff00}— Данный предмет дополнительно даёт %s.", string, count[id] == 0 ? "\n" : "", (f(mysql_string, 128, accessoryBuff_name[1][i], buff), mysql_string)), count[id]++;
		}
	}

	return true;
}
stock AddAccessoryUpgradeData(playerid, id, cell_type, item_slot, type_invent, string[], len = sizeof(string))
{
    new ID, item_id, enchant, mending;
    new bool:is_shadow_moon;

    if(!type_invent)
    {
        switch(cell_type)
        {
            case 0:
            {
                item_id = Inventory[id != -1 ? id : playerid][0][item_slot];
                enchant = Inventory[id != -1 ? id : playerid][4][item_slot];
                mending = Inventory[id != -1 ? id : playerid][5][item_slot];
            }
            case 1:
            {
                item_id = AksSlot[playerid][0][item_slot];
                enchant = AksSlot[playerid][1][item_slot];
                mending = AksSlot[playerid][2][item_slot];
            }
            case 6:
            {
                item_id = CentralMarketItems[id][pTemp[playerid][pCentralMarketSelectId]][1][item_slot];
                enchant = Inventory[CentralMarket[id][crOwnedId]][4][CentralMarketItems[id][pTemp[playerid][pCentralMarketSelectId]][0][item_slot]];
                mending = Inventory[CentralMarket[id][crOwnedId]][5][CentralMarketItems[id][pTemp[playerid][pCentralMarketSelectId]][0][item_slot]];
            }
            default:
            {
                item_id = id;
            }
        }

        is_shadow_moon = (item_id == SHADOW_MOON_ITEM_ID);
    }
    else
    {
        ID = Int_GetPlayerData(playerid, "KIOSK_AREA");

        is_shadow_moon = (Kiosk[ID][kItems][item_slot] == SHADOW_MOON_ITEM_ID);

        item_id = Kiosk[ID][kRazbor][item_slot]
            ? Kiosk[ID][kRazbor][item_slot]
            : Kiosk[ID][kItems][item_slot];

        enchant = Kiosk[ID][kItemsZatochka][item_slot];
        mending = 100;
    }

    if(!is_shadow_moon && IsASkinInv(item_id) && ItemsInfo[item_id][itemModel] < 312)
    {
        f(string, len, "%s\n{BD8686}Этот скин может изнашиваться.", string);
        return 1;
    }

    f(string, len, "%s\n\n{FFFFFF}Характеристики:", string);

    f(string, len,
        "%s\n - Улучшения: {FDCF28}%d/%d{FFFFFF}",
        string,
        enchant,
        is_shadow_moon ? SHADOW_MOON_MAX_LEVEL : (IsASkinInv(item_id) ? 12 : 13)
    );

    f(string, len,
        "%s\n - Прочность: {%s}%d/100{FFFFFF}",
        string,
        mending < 20 ? "BD8686" : "8CBD86",
        mending
    );

    if(IsAAks(item_id) || IsASkinInv(item_id) || is_shadow_moon)
    {
        for(new i, count, buff; i < sizeof(accessoryBuff_name); i++)
        {
            buff = FindAccessoryBuffUsed(item_id, enchant, i);

            if(buff <= 0)
                continue;

            f(string, len, "%s%s%s{BD8686}[%d]{FFFFFF}",
                string,
                count % 2 ? " " : "\n",
                !count ? " - Бонус от улучшения: " : "",
                buff
            );

            count++;
        }

        if(IsAAks(item_id))
        {
            if(ItemsInfo[item_id][itemAccesotySlot] != 7)
            {
                f(string, len,
                    "%s\n\n{FFFFFF}* При улучшении увеличиваются характеристики аксессуара.",
                    string
                );
            }

            if(enchant == 13)
            {
                strcat(string,
                    "\n{cccccc}* При улучшении заточки на +13, даёт +9 к Макс. Брони и +4 к Макс. HP",
                    len
                );
            }
        }
        else
        {
            strcat(string, "\n\n{FFFFFF}* При улучшении увеличивает защиту", len);
            strcat(string, "\n{FFFFFF}* При улучшении восстанавливает здоровье (если сытость больше 50%)", len);
            strcat(string, "\n{FFFFFF}* При улучшении увеличивает урон", len);
            strcat(string, "\n{FFFFFF}* При улучшении увеличивает шанс критического урона", len);
            strcat(string, "\n{FFFFFF}* При улучшении увеличивает максимальное кол-во HP", len);
            strcat(string, "\n\n\n{00FF00}Этот скин имеет специальное свойство: не изнашиваться.", len);
        }
    }

    return 1;
}
stock SetPlayerAccessoryWeapon(playerid, item, count = 1)
{
	switch item do
	{
		case 688: _GiveGun(playerid, 1, count);
		case 689: _GiveGun(playerid, 5, count);
		case 691: _GiveGun(playerid, 6, count);
		case 681: _GiveGun(playerid, 24, count);
		case 4188: _GiveGun(playerid, 22, count);
		case 682: _GiveGun(playerid, 25, count);
		case 683: _GiveGun(playerid, 29, count);
		case 684: _GiveGun(playerid, 30, count);
		case 685: _GiveGun(playerid, 31, count);
		case 686: _GiveGun(playerid, 33, count);
	}

	ApplyAnimationEx(playerid, "RIFLE", "RIFLE_load", 4.0, 0, 0, 0, 0, 0, 1);
	f(global_str, 125, "%s[%d] достал оружие из кармана.", PN(playerid), playerid);
    ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
	SCMF(playerid, COLOR_VALIK, "[Информация] {FFFFFF}Вы достали из кармана '%s' с боеприпасами %d", ItemsInfo[item][itemName], count);
	DeleteItem(playerid, item, count);

	return closeuse(playerid);
}

stock AddItem(playerid, itemid, amount = 1, color = 0, id = -1, enchant = 0, mending = -1, ending = 0, const numberData[] = "", time = 0, uid1 = 0)
{
if(itemid < 0 || itemid >= sizeof(ItemsInfo) || !amount) return false;

	if(itemid < 0 || itemid >= sizeof(ItemsInfo) || !amount) return false;

	if(IsAAks(itemid))
		mending = 100;

	if(!(InventoryOpen{playerid} || Int_GetPlayerData(playerid, "OtherInventOpen")))
   		SCMF(playerid, COLOR_YELLOW, "Вам был добавлен предмет '%s'%s. Откройте инвентарь, используйте %s", ItemsInfo[itemid][itemName], amount >= 2 ? (str_f(" (%d шт)", amount)) : ending ? (str_f(" на %i %s", UNIX_GET_TIME(ending), UNIX_GET_TIME_NAME(ending, true))) : "", GetPlayerLauncher(playerid) == 2 ? "МЕНЮ" : "клавишу 'Y' или /invent");

	if(GetString(ItemsInfo[itemid][itemName], "DELETED"))
		return false;

	if(amount > 0)
	{
		new stack_limit = ItemsInfo[itemid][itemStack];
		new available;
		if(stack_limit < 1) stack_limit = 1;
		for(new i; i < PI[playerid][pInvCell]; i++)
		{
			if(Inventory[playerid][0][i] == itemid && Inventory[playerid][1][i] < stack_limit)
				available += stack_limit - Inventory[playerid][1][i];
			else if(!Inventory[playerid][0][i])
				available += stack_limit;
		}
		if(available < amount)
			return SCM(playerid, COLOR_RED, "[Ошибка] {FFFFFF}У вас не хватает места в инвентаре!");
	}

	for(new i; i < PI[playerid][pInvCell]; i++)
    {
        if(Inventory[playerid][0][i] != itemid) continue;

		if(ItemsInfo[itemid][itemStack] > Inventory[playerid][1][i])
		{
			if(amount < ItemsInfo[itemid][itemStack])
			{
				if(amount+Inventory[playerid][1][i] < ItemsInfo[itemid][itemStack])
				{
					Inventory[playerid][1][i] += amount;
					amount = 0;
				}
				else
				{
					amount = Inventory[playerid][1][i]+amount-ItemsInfo[itemid][itemStack];
					Inventory[playerid][1][i] = ItemsInfo[itemid][itemStack];
				}
			}
			else
			{
				amount -= ItemsInfo[itemid][itemStack]-Inventory[playerid][1][i];
				Inventory[playerid][1][i] = ItemsInfo[itemid][itemStack];
			}
			if(shopopen{playerid} || InventoryOpen{playerid} || Int_GetPlayerData(playerid, "OtherInventOpen") || PI[playerid][pCustomInterface][4] || kioskopen{playerid}) 
				InventSlotUpdate(playerid, GetInvID(playerid, i, 1), i);
		}

        if(amount <= 0)
			return SaveInventory(playerid);
   }

    for(new i; i < PI[playerid][pInvCell]; i++)
    {
        if(Inventory[playerid][0][i]) continue;
		
		Inventory[playerid][0][i] = itemid;

		if(itemid == 762)
			sscanf(numberData, "P<|>s[10]s[10]s[10]", InventoryNumber[playerid][0][i], InventoryNumber[playerid][1][i], InventoryNumber[playerid][2][i]), SaveNumbers(playerid);

		Inventory[playerid][1][i] = (ItemsInfo[itemid][itemStack] > amount ? amount : ItemsInfo[itemid][itemStack]);
		Inventory[playerid][2][i] = color;
		Inventory[playerid][3][i] = id;
		Inventory[playerid][4][i] = enchant;
		Inventory[playerid][5][i] = mending;
		Inventory[playerid][6][i] = ending;
		ArendaInfo_INT[playerid][0][i] = time;
		ArendaInfo_INT[playerid][1][i] = uid1;

		if itemid == 7216 || itemid == 7217 || itemid == 7218 *then {
			PI[playerid][pNFTItem][PI[playerid][pNFTSet]] = i;
			PI[playerid][pNFTTime][PI[playerid][pNFTSet]] = 0;
			PI[playerid][pNFTSet]++;
			UpdatePlayerDataInt(playerid, "NFTSet", PI[playerid][pNFTSet]);
		}

		if(kioskopen{playerid}) {
			new ID = Int_GetPlayerData(playerid, "KIOSK_AREA");
			if GetString(BizData[Kiosk[ID][KBizID]][bOwner], PN(playerid)) *then InventSlotUse[playerid][i] = false;
			CreateSlotShop(playerid, 98, 0);
		}
        
		if(ItemsInfo[itemid][itemStack] > amount)
		{
			Inventory[playerid][1][i] = amount;
			amount = 0;

			if(shopopen{playerid} || InventoryOpen{playerid} || Int_GetPlayerData(playerid, "OtherInventOpen") || kioskopen{playerid} || PI[playerid][pCustomInterface][4]) 
				InventSlotUpdate(playerid, GetInvID(playerid, i, 1), i);
			
			return SaveInventory(playerid);
		}
		else 
		{
			Inventory[playerid][1][i] = ItemsInfo[itemid][itemStack];
			amount -= ItemsInfo[itemid][itemStack];

			if(shopopen{playerid} || InventoryOpen{playerid} || Int_GetPlayerData(playerid, "OtherInventOpen") || kioskopen{playerid} || PI[playerid][pCustomInterface][4])
				InventSlotUpdate(playerid, GetInvID(playerid, i, 1), i);
		}

        if(amount <= 0)
			return SaveInventory(playerid);
    }

	return true;
}

stock DeleteItem(playerid, itemid, amount = 1)
{
	for(new i,j; i < PI[playerid][pInvCell]; i++)
	{
		if(Inventory[playerid][0][i] != itemid || InventSlotUse[playerid][i] && itemid != 3207) continue;
		j = Inventory[playerid][1][i];
		Inventory[playerid][1][i] -= amount;
		amount -= j;
		if(Inventory[playerid][1][i] < 1) Inventory[playerid][1][i] = Inventory[playerid][0][i] = 0; 
		if(shopopen{playerid} || InventoryOpen{playerid} || Int_GetPlayerData(playerid, "OtherInventOpen") || kioskopen{playerid} || PI[playerid][pCustomInterface][4]) InventSlotUpdate(playerid, GetInvID(playerid, i, 1), i);
		if(amount <= 0)
			return SaveInventory(playerid);
	}

	return false;
}

stock ClearItem(playerid, slot, count)
{
	if(count < Inventory[playerid][1][slot])
		Inventory[playerid][1][slot] -= count;

	else
	{
		for(new i; i < 8; i++)
		{
			if(i < 3) InventoryNumber[playerid][i][slot] = "";
			Inventory[playerid][i][slot] = 0;
		}
	}
	
	if(shopopen{playerid} || EnchantWork{playerid} || InventoryOpen{playerid} || Int_GetPlayerData(playerid, "OtherInventOpen") || kioskopen{playerid} || PI[playerid][pCustomInterface][4])
		InventSlotUpdate(playerid, GetInvID(playerid, slot, 1), slot);

	return false;
}


stock onboard(playerid)
{
	if(!addboard[playerid])
	{
	    RemovePlayerAttachedObject(playerid, 5);
		SetPlayerAttachedObject(playerid,6,2406,6,0.0000,0.037000,0.000000,1.299999,8.300021,-0.899996,0.583000,1.000000,0.685999);
		SCM(playerid, COLOR_GREEN, "Вы взяли доску в руку, чтобы его использовать зажмите 'КЛАВИШУ ДЛЯ БЕГА'");
		return addboard[playerid] = 1;
	}
	
	return RemovePlayerAttachedObject(playerid, 6), SetPlayerAccessory(playerid, AksSlot[playerid][0][5], 5), addboard[playerid] = 0;
}

stock OnPlayerCloseInventMenu(playerid)
{
	ColorSlotReset(playerid);
	AksVidStatus[playerid][5] = 0;
	if(PickInvent[playerid] != InventoryMaxSlot+1) HideInventMenuTD(playerid), InventSlotUpdate(playerid, PickInventSlot[playerid], PickInvent[playerid]);
	PickInvent[playerid] = InventoryMaxSlot+1;
	return true;
}

stock HideInventMenuTD(playerid)
{
	for(new i; i < 18; i++) 
		DestroyPlayerTD(playerid, InventMenuTD[playerid][i]);
		
	return true;
}

stock ShowInventMenuTD(playerid, item, item_stack, type, &PlayerText:td_cell, slot) {
	HideInventMenuTD(playerid);

	new Float:cell_position[2], count, Float:button_position[][] = { {14.0, 16.572998}, {28.583344, 31.156342}, {43.166657, 45.739655}, {57.75, 60.322998}, {72.333343, 74.906341} };
	GetPosTD(playerid, td_cell, cell_position[0], cell_position[1]);

	cell_position[1] += 10;
	pTemp[playerid][tItemId] = item;
	pTemp[playerid][tType] = type;
	pTemp[playerid][tSlot] = slot;

	InventMenuTD[playerid][5] = CreatePlayerTextDraw(playerid, cell_position[0]-8.8125, cell_position[1]+12.75, "particle:shad_bike");
	InventMenuTD[playerid][6] = CreatePlayerTextDraw(playerid, cell_position[0]+23.6875, cell_position[1]+12.75, "particle:shad_bike");
	InventMenuTD[playerid][7] = CreatePlayerTextDraw(playerid, cell_position[0]+30.299987, cell_position[1]+14.25, "usebox"); 

	switch(type)
	{
		case 0:
		{
			if(ItemsInfo[item][itemUseable] || IsAAks(item) || IsASkinInv(item) || IsPlayerInAnyVehicle(playerid) && IsAOwnableCar(GetPlayerVehicleID(playerid)))
				InventMenuTD[playerid][0] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], ItemsInfo[item][itemUseable] ? "USE" : "PUT"), count++;
			if(item_stack > 1 || IsAAks(item)) InventMenuTD[playerid][1] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], IsAAks(item) ? "RENT" : "SPLIT"), count++;
			if(ItemsInfo[item][itemDroppable]) InventMenuTD[playerid][2] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], "DROP"), count++;
			InventMenuTD[playerid][3] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], "INFO"), count++;
			InventMenuTD[playerid][4] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], "CLOSE"), count++;
		}
		case 1, 2:
		{
			if(IsAAks(item) && ItemsInfo[item][itemUseable] || type == 2)
				InventMenuTD[playerid][0] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], type == 2 ? (item == 6267 ? "COLOR" : "EDIT") : "USE"), count++;
			InventMenuTD[playerid][1] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], "TAKE"), count++;
			if(IsAAks(item)) InventMenuTD[playerid][2] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], "EDIT"), count++;
			InventMenuTD[playerid][3] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], "INFO"), count++;
			InventMenuTD[playerid][4] = CreatePlayerTextDraw(playerid, cell_position[0]+12.75, cell_position[1]+button_position[count][1], "CLOSE"), count++;
		}
	}
	for(new i; i < 8; i++) 
	{
		if(i <= 4) {
			PlayerTextDrawLetterSize(playerid, InventMenuTD[playerid][i], i == 4 ? 0.138828 : 0.148828, 0.818733),
			PlayerTextDrawTextSize(playerid, InventMenuTD[playerid][i], 7.368598, 16.147522),
			PlayerTextDrawAlignment(playerid, InventMenuTD[playerid][i], 2),
			PlayerTextDrawColor(playerid, InventMenuTD[playerid][i], i == 4 ? 0xBE5555FF : 0xFFFFFFFF),
			PlayerTextDrawUseBox(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawBoxColor(playerid, InventMenuTD[playerid][i], 0x80808080),
			PlayerTextDrawSetShadow(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawSetOutline(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawBackgroundColor(playerid, InventMenuTD[playerid][i], 0x00000000),
			PlayerTextDrawFont(playerid, InventMenuTD[playerid][i], 2),
			PlayerTextDrawSetProportional(playerid, InventMenuTD[playerid][i], 1),
			PlayerTextDrawSetSelectable(playerid, InventMenuTD[playerid][i], 1);
		}


		else if(i >= 5 && i < 7)
			PlayerTextDrawAlignment(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawLetterSize(playerid, InventMenuTD[playerid][i], 0.480000, 1.120000),
			PlayerTextDrawTextSize(playerid, InventMenuTD[playerid][i], 10.625000, 15.0*count),
			PlayerTextDrawColor(playerid, InventMenuTD[playerid][i], 0x00000070),
			PlayerTextDrawUseBox(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawBoxColor(playerid, InventMenuTD[playerid][i], 0x80808080),
			PlayerTextDrawSetShadow(playerid, InventMenuTD[playerid][i], 2),
			PlayerTextDrawSetOutline(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawBackgroundColor(playerid, InventMenuTD[playerid][i], 0x000000FF),
			PlayerTextDrawFont(playerid, InventMenuTD[playerid][i], 4),
			PlayerTextDrawSetProportional(playerid, InventMenuTD[playerid][i], 1),
			PlayerTextDrawSetSelectable(playerid, InventMenuTD[playerid][i], 0);

		else if(i == 7)
			PlayerTextDrawTextSize(playerid, InventMenuTD[playerid][i], cell_position[0]-5.0, 0.0),
			PlayerTextDrawLetterSize(playerid, InventMenuTD[playerid][i], 0.000000, 1.56995325*count),
			PlayerTextDrawAlignment(playerid, InventMenuTD[playerid][i], 1),
			PlayerTextDrawColor(playerid, InventMenuTD[playerid][i], 0xE1E1E1FF),
			PlayerTextDrawUseBox(playerid, InventMenuTD[playerid][i], 1),
			PlayerTextDrawBoxColor(playerid, InventMenuTD[playerid][i], 0x000000AA),
			PlayerTextDrawSetShadow(playerid, InventMenuTD[playerid][i], 2),
			PlayerTextDrawSetOutline(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawBackgroundColor(playerid, InventMenuTD[playerid][i], 0x000000FF),
			PlayerTextDrawFont(playerid, InventMenuTD[playerid][i], 0),
			PlayerTextDrawSetProportional(playerid, InventMenuTD[playerid][i], 1),
			PlayerTextDrawSetSelectable(playerid, InventMenuTD[playerid][i], 0);
    
		PlayerTextDrawShow(playerid, InventMenuTD[playerid][i]);
  }
  
  	return true;
}


stock OnPlayerClickSlot(playerid, slot)
{
	GiveColorCell(playerid);
	
	for(new i; i < 18; i++)
	{
		if(i < 8) 
			AksVidStatus[playerid][i] = AksVid[playerid][i] = 0;

		DestroyPlayerTD(playerid, InventMenuTD[playerid][i]);
	}
	
	new sloT = slot+(36*PI[playerid][pInvPage]);

	PlayerTextDrawSetSelectable(playerid, Kletka[playerid][slot], 0);
	PlayerTextDrawColor(playerid, Kletka[playerid][slot], 0x777777FF);
	ShowPlayerTD(playerid, Kletka[playerid][slot]), PlayerTextDrawHide(playerid, KletkaText[playerid][slot]);

	return ShowInventMenuTD(playerid, Inventory[playerid][0][sloT], Inventory[playerid][1][sloT], 0, Kletka[playerid][slot], sloT);
}

