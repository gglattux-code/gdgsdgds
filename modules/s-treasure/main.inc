enum treasure_pos 
{
	bool:treasureSet,
	Float:treasurePos[3]
}

new Treasure_Pos[][treasure_pos] = 
{
    {true, {1016.8563, -1573.1364, 43.2960}},
	{true, {1066.8278,-1636.3401,38.8385}},
	{true, {1036.0558,-1651.0031,39.8003}},
	{true, {1000.3384,-1649.3459,40.5288}},
	{true, {966.0928,-1588.3636,40.5854}},
	{true, {975.0915,-1559.0718,40.1666}},
	{true, {1005.1499,-1533.4978,39.9220}},
	{true, {1022.6721,-1506.1500,39.3279}},
	{true, {1031.0018,-1490.0995,40.0789}},
	{true, {1057.2870,-1526.7815,39.6056}},
	{true, {1048.6962,-1541.8185,39.5429}},
	{true, {1062.2190,-1555.1199,39.5367}},
	{true, {1058.5625,-1592.2017,38.9820}}
};

enum E_TREASURE_PRIZE {
    TreasureItem,
    MaxCount
};
new TreasureIDPlayer[MAX_PLAYERS][6],
    TreasureCountPlayer[MAX_PLAYERS][6];

new TreasurePrize[][E_TREASURE_PRIZE] = {
    {3033, 1},
    {9, 1},
    {2, 16},
    {1209, 17},
    {1209, 25},
    {1, 10},
    {982, 10},
    {983, 10},
    {984, 10},
    {985, 10},
    {986, 10},
    {8, 10},
    {9, 10},
    {10, 15},
    {5295, 1},
    {5297, 1},
    {5299, 1},
    {5295, 1},
    {5295, 1},
    {5295, 1},
    {5295, 1},
    {5295, 1},
    {5295, 1},
    {1209, 50}
};

new Treasure_GalaktionPickup = -1;
new Treasure_ExchangePickup = -1;
new Treasure_InYard[MAX_PLAYERS];
new Treasure_View[MAX_PLAYERS];
new Treasure_SelectedPrize[MAX_PLAYERS];
new Treasure_ExchangeItem[MAX_PLAYERS];
new Treasure_HelpPage[MAX_PLAYERS];
new Treasure_DigCount[MAX_PLAYERS];
new Treasure_Loaded[MAX_PLAYERS];
new Treasure_HourStamp;
new Treasure_HourDigCount;
new Treasure_LastRadarTick[MAX_PLAYERS];
new Treasure_LastRadarLevel[MAX_PLAYERS] = {-1, ...};

new const Treasure_ExchangeItems[15] = {5950,5844,5847,5848,5849,5850,5852,5854,5855,5856,5857,5858,5859,5860,5861};
new const Treasure_ExchangePrices[15] = {100000,10000,5000,20000,20000,20000,10000,5000,5000,10000,2000,5000,20000,25000,20000};

forward Treasure_LoadData(playerid, accountid);
public Treasure_LoadData(playerid, accountid)
{
    if(!IsPlayerConnected(playerid) || PI[playerid][pID] != accountid) return 0;
    if(cache_num_rows()) cache_get_value_name_int(0, "dug", Treasure_DigCount[playerid]);
    Treasure_Loaded[playerid] = true;
    return 1;
}

stock Treasure_Init()
{
    mysql_tquery(mysql, "CREATE TABLE IF NOT EXISTS `treasure_player` (`account_id` INT NOT NULL, `dug` INT NOT NULL DEFAULT 0, PRIMARY KEY (`account_id`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    Treasure_GalaktionPickup = CreateDynamicPickup(19197, 23, 722.9733, -1010.9571, 32.0040, -1);
    Treasure_ExchangePickup = CreateDynamicPickup(19197, 23, 719.2059, -1005.6346, 32.2513, -1);
    CreateDynamic3DTextLabel("?????????\n{D3D3D3}????????", 0xC7AB65FF, 722.6191, -1011.5609, 32.7040, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0);
    CreateDynamic3DTextLabel("[ ???????? ]\n\n{FFFFFF}????? ????? ???????? ?????? ?? ???????", 0x73B461FF, 719.2059, -1005.6346, 32.9513, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0);
    Treasure_HourStamp = gettime();
    Treasure_HourDigCount = 0;
    for(new i; i < sizeof(Treasure_Pos); i++) Treasure_Pos[i][treasureSet] = true;
    return 1;
}

stock Treasure_Level(playerid)
{
    new dug = Treasure_DigCount[playerid];
    if(dug >= 180) return 10;
    if(dug >= 170) return 9;
    if(dug >= 160) return 8;
    if(dug >= 150) return 7;
    if(dug >= 140) return 6;
    if(dug >= 130) return 5;
    if(dug >= 120) return 4;
    if(dug >= 110) return 3;
    if(dug >= 100) return 2;
    return 1;
}

stock Treasure_SaveProgress(playerid)
{
    if(!pTemp[playerid][tAuthorized] || PI[playerid][pID] <= 0) return 0;
    mysql_tquery(mysql, (str_f("INSERT INTO `treasure_player` (`account_id`,`dug`) VALUES (%d,%d) ON DUPLICATE KEY UPDATE `dug`=VALUES(`dug`)", PI[playerid][pID], Treasure_DigCount[playerid])));
    return 1;
}

stock Treasure_Notify(playerid, const type[], const title[], const description[], duration = 3000)
{
    new payload[512];
    format(payload, sizeof(payload), "window.executeEvent('cef.addNotification', JSON.stringify([{\"type\":\"%s\",\"title\":\"%s\",\"description\":\"%s\",\"duration\":%d}]));", type, title, description, duration);
    executeEvent(playerid, 0, payload);
    return 1;
}

stock Treasure_CloseRadar(playerid)
{
    if(IsValidDynamicArea(pTemp[playerid][tZoneClad][0])) DestroyDynamicArea(pTemp[playerid][tZoneClad][0]);
    if(IsValidDynamicArea(pTemp[playerid][tZoneClad][1])) DestroyDynamicArea(pTemp[playerid][tZoneClad][1]);
    pTemp[playerid][tZoneClad][0] = INVALID_STREAMER_ID;
    pTemp[playerid][tZoneClad][1] = INVALID_STREAMER_ID;
    pTemp[playerid][tZoneStats] = false;
    pTemp[playerid][tStatusClad] = 0;
    Treasure_View[playerid] = 0;
    if(ShowTypeOpen[playerid] == 10) ShowTypeOpen[playerid] = 0;
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[ null ]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[false,true]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
    showPlayerHud(playerid);
    return 1;
}

stock Treasure_ShowTools(playerid)
{
    new level = Treasure_Level(playerid), body[1000];
    format(body, sizeof(body), "{959595}???????????? ??????\t{959595}???? ?????????????\t{959595}???????? R-Cola\t{959595}????\n{FFFFFF}?????? ????????????\t{97CD7C}-\t{97CD7C}-\t{97CD7C}8000 ???.\n{FFFFFF}?????? ????????????????\t{97CD7C}?? 5 ??????\t{97CD7C}50000 ??.\t{97CD7C}-\n{FFFFFF}?????? ??????????????\t{97CD7C}?? 10 ??????\t{97CD7C}100000 ??.\t{97CD7C}-\n{FFFFFF}??????????????? ????????????\t{97CD7C}-\t{97CD7C}-\t{97CD7C}10000 ???.\n{FFFFFF}??????????????? ??????????\t{97CD7C}?? 3 ??????\t{97CD7C}5000 ??.\t{97CD7C}-\n{FFFFFF}??????????????? ????????????????\t{97CD7C}?? 5 ??????\t{97CD7C}10000 ??.\t{97CD7C}-\n{FFFFFF}??????????????? ???????\t{97CD7C}?? 10 ??????\t{97CD7C}15000 ??.\t{97CD7C}-");
    SPD(playerid, 320, DIALOG_STYLE_TABLIST_HEADERS, (str_f("{F15F2C}????? (??? ??????? %d)", level)), body, "??????", "?????");
    return 1;
}

stock Treasure_ShowHelp(playerid)
{
    SPD(playerid, 321, DIALOG_STYLE_LIST, "{F15F2C}????? ????????????? > ??????", "??? ?????????? ???????\n??? ?????????? ????????????????\n????? ????? ???????? R-Cola?\n??? ????????? ??????? ??????????????\n??? ?????? ??????\n??? ????? ?????????", "?????", "???????");
    return 1;
}

stock Treasure_ShowHelpPage(playerid, page)
{
    new title[96], body[1500];
    switch(page)
    {
        case 0:
        {
            title = "{F15F2C}????????????? > ??????";
            body = "{73B461}[ ??? ?????????? ??????? ]{FFFFFF}\n\n{FDCF28}?????? ????????????{FFFFFF}\n??????? ?????? ??? ?????? ? ?????????? ??????.\n\n{FDCF28}?????? ????????????????{FFFFFF}\n???? ??????? ???????? ? ?????? 4Ц5. ????? ??????? ?????????? ??????????? ??????.\n\n{FDCF28}?????? ?????????????? ? ????????? ??????{FFFFFF}\n???? ??????? ???????? ? ??????? ? ?????? 4Ц5. ????? ????????? ?????????? ??????????? ?????? ? 2, 3 ??? 5 ???.\n\n{FDCF28}??????????? ???? ????? ????? ?????? ? ??????? ?????????????? ??? ????????? ???????.";
        }
        case 1:
        {
            title = "{F15F2C}????????????? > ??????";
            body = "{73B461}[ ??? ?????????? ???????????????? ]{FFFFFF}\n\n{FDCF28}??????????????? ????????????{FFFFFF}\n?????? ????? Ч 1.0 ?. ????? ? ????? ???????? ? ?????? 4Ц5 Ч +0%.\n\n{FDCF28}??????????????? ??????????{FFFFFF}\n?????? ????? Ч 1.0 ?. ????? ? ????? ???????? ? ?????? 4Ц5 Ч +3%.\n\n{FDCF28}??????????????? ????????????????{FFFFFF}\n?????? ????? Ч 2.0 ?. ????? ? ????? ???????? ? ?????? 4Ц5 Ч +5%.\n\n{FDCF28}??????????????? ???????{FFFFFF}\n?????? ????? Ч 3.5 ?. ????? ? ????? ???????? ? ?????? 4Ц5 Ч +7%.\n\n{FDCF28}????????????, ??????? ? ???????????? ???????????????{FFFFFF}\n?????? ????? Ч 2.0 ?. ????? ? ????? ???????? ? ?????? 4Ц5 Ч +7%.\n\n{FDCF28}?????? ???????????? ???????????????? ??????? ?? ?????. ??????? ??????? ?? ????????????? ? ??????? ??????????? Ч ??????????? ???????.";
        }
        case 2:
        {
            title = "{F15F2C}????????????? > ??????";
            body = "{73B461}[ ??? ????? ???????? R-Cola? ]{FFFFFF}\n\n??? ?????? ?????? ?? ???? ??????, ?? ??????? ???????? ?????????? ?????????? ??????????? ??? ??????. ? ???? ?????????? ??????????? ????? ????? ?????? ?????. ???? ??? ?? ?????, ?? ????? ??????? ?????? ???????.";
        }
        case 3:
        {
            title = "{F15F2C}????? ?????????????";
            format(body, sizeof(body), "{73B461}[ ??? ????????? ??????? ?????????????? ]{FFFFFF}\n\n????? ????????? ???????, ?????????? ?????????? ?????.\n\n1 ??????? Ч ? ?????? ??????.\n2 ??????? Ч 100 ??????.\n3 ??????? Ч 110 ??????.\n4 ??????? Ч 120 ??????.\n5 ??????? Ч 130 ??????.\n6 ??????? Ч 140 ??????.\n7 ??????? Ч 150 ??????.\n8 ??????? Ч 160 ??????.\n9 ??????? Ч 170 ??????.\n10 ??????? Ч 180 ??????.\n\n{73B461}??? ??????? ???????:{FFFFFF} %d\n{73B461}?????????? ?????????? ??????:{FFFFFF} %d\n\n{CCCCCC}?????? ??????? ????????? +1%% ? ???????? ????? ?????? ??????.", Treasure_Level(playerid), Treasure_DigCount[playerid]);
        }
        case 4:
        {
            title = "{F15F2C}????????????? > ??????";
            body = "{73B461}[ ??? ?????? ?????? ]{FFFFFF}\n\n??????? ???????? ????????? ?? ?????? ?? ???????. ??????????????? ???????? ?????? ?? ?????????? ?????????????. ???????? ??????????????? ? ??????, ????????? ??????? ?????? ? ??????? F ????? ????????????? ?????.";
        }
        case 5:
        {
            title = "{F15F2C}????????????? > ??????";
            body = "{73B461}[ ??? ????? ????????? ]{FFFFFF}\n\n??? ?????? ??????????? ????????, ???????? ??????, ??????????, ???????? R-Cola ? ?????? ?????????? ???????. ?????? ?????? ??????????? ???????? ??? ????????.";
        }
    }
    SPD(playerid, 322, DIALOG_STYLE_MSGBOX, title, body, "?????", "");
    return 1;
}

stock Treasure_BuyTool(playerid, listitem)
{
    new itemid, cash, caps, level = Treasure_Level(playerid);
    switch(listitem)
    {
        case 0: itemid = 1205, cash = 8000;
        case 1: itemid = 1206, caps = 50000;
        case 2: itemid = 1207, caps = 100000;
        case 3: itemid = 1201, cash = 10000;
        case 4: itemid = 1202, caps = 5000;
        case 5: itemid = 1203, caps = 10000;
        case 6: itemid = 1204, caps = 15000;
        default: return 0;
    }
    if((listitem == 1 && level < 5) || (listitem == 2 && level < 10) || (listitem == 4 && level < 3) || (listitem == 5 && level < 5) || (listitem == 6 && level < 10))
        return Treasure_Notify(playerid, "error", "??????", "????????????? ??????? ?????? ?????????????", 2500);
    if(cash && PI[playerid][pMoney] < cash) return Treasure_Notify(playerid, "error", "??????", "???????????? ?????", 2500);
    if(caps && GetCount(playerid, 1209) < caps) return Treasure_Notify(playerid, "error", "??????", "???????????? ???????? R-Cola", 2500);
    if(!AddItem(playerid, itemid, 1)) return Treasure_Notify(playerid, "error", "??????", "???????????? ????? ? ?????????", 2500);
    if(cash) GiveMoney(playerid, -cash);
    if(caps) DeleteItem(playerid, 1209, caps);
    SaveInventory(playerid);
    Treasure_Notify(playerid, "succeeded", "???????", (str_f("?? ??????? ????????? %s", ItemsInfo[itemid][itemName])), 4000);
    return 1;
}

stock Treasure_ShowExchange(playerid)
{
    new json[2048], entry[160];
    json[0] = EOS;
    for(new i; i < sizeof(Treasure_ExchangeItems); i++)
    {
        format(entry, sizeof(entry), "{\"id\":%d,\"title\":\"%s\",\"img\":\"%d.webp\",\"price\":%d,\"currency\":\"R-Cola\"}%s", i, ItemsInfo[Treasure_ExchangeItems[i]][itemName], i == 0 ? 5950 : i == 1 ? 5844 : i == 2 ? 5847 : i == 3 ? 5848 : i == 4 ? 5849 : i == 5 ? 5850 : i == 6 ? 5852 : i == 7 ? 5854 : i == 8 ? 5855 : i == 9 ? 5856 : i == 10 ? 5857 : i == 11 ? 5858 : i == 12 ? 5859 : i == 13 ? 5860 : 5861, Treasure_ExchangePrices[i], i + 1 == sizeof(Treasure_ExchangeItems) ? "" : ",");
        strcat(json, entry, sizeof(json));
    }
    Treasure_View[playerid] = 2;
    ShowTypeOpen[playerid] = 11;
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"ShopCatalog\"]');");
    cursorPlayer(playerid, 57, true);
    hidePlayerHud(playerid);
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([[]]));");
    executeEvent(playerid, 0, "window.executeEvent('event.mountain.testDrive.initializeText', '[{\"title\":\"????????\",\"desc\":\"??????????? ???????? ?? ???????\"}]');");
    executeEvent(playerid, 0, (str_f("window.executeEvent('event.mountain.testDrive.addVehicles', '[[%s]]');", json)));
    return 1;
}

stock Treasure_ShowPrizeCatalog(playerid)
{
    new json[1600], entry[220], itemid, amount, price, count;
    json[0] = EOS;
    for(new i; i < 5; i++)
    {
        itemid = TreasureIDPlayer[playerid][i];
        amount = TreasureCountPlayer[playerid][i];
        if(itemid < 0 || itemid >= sizeof(ItemsInfo) || amount < 1) continue;
        price = (itemid == 2 || itemid == 1209) ? amount : 0;
        if(count) strcat(json, ",", sizeof(json));
        format(entry, sizeof(entry), "{\"id\":%d,\"title\":\"%s\",\"img\":\"%d.webp\",\"price\":%d}", i, ItemsInfo[itemid][itemName], itemid, price);
        strcat(json, entry, sizeof(json)); count++;
    }
    if(!count) return Treasure_Notify(playerid, "error", " лад", "Ќе удалось сформировать список наград", 2500);
    Treasure_View[playerid] = 1;
    ShowTypeOpen[playerid] = 10;
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([[]]));");
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"ShopCatalog\"]');");
    cursorPlayer(playerid, 57, true);
    hidePlayerHud(playerid);
    executeEvent(playerid, 0, "window.executeEvent('event.mountain.testDrive.initializeText', '[{\"title\":\"\\xCA\\xEB\\xE0\\xE4\",\"desc\":\"\\xD1\\xEE\\xE4\\xE5\\xF0\\xE6\\xE8\\xEC\\xEE \\xEA\\xEB\\xE0\\xE4\\xE0\"}]');");
    executeEvent(playerid, 0, (str_f("window.executeEvent('event.mountain.testDrive.addVehicles', '[[%s]]');", json)));
    return 1;
}

stock Float:Treasure_DetectorRadius(playerid)
{
    switch(AksSlot[playerid][0][2])
    {
        case 1201, 1202: return 1.0;
        case 1203: return 2.0;
        case 1204: return 3.5;
    }
    return 0.0;
}
stock TreasureFunction(playerid, id_function, id = 0)
{
    switch(id_function)
    {
        case 0:
        {
            if(!IsPlayerInDynamicArea(playerid, gAreas[arClad])) return 0;
            Treasure_InYard[playerid] = true;
            if(gettime() - Treasure_HourStamp >= 3600)
            {
                Treasure_HourStamp = gettime();
                Treasure_HourDigCount = 0;
                for(new i; i < sizeof(Treasure_Pos); i++) Treasure_Pos[i][treasureSet] = true;
            }
            if(AksSlot[playerid][0][2] < 1201 || AksSlot[playerid][0][2] > 1204) return 0;
            if(!pTemp[playerid][tZoneStats])
            {
                new id_zone = -1;
                new Float:px, Float:py, Float:pz, Float:best = 999999.0;
                GetPlayerPos(playerid, px, py, pz);
                for(new i; i < sizeof(Treasure_Pos); i++)
                {
                    if(!Treasure_Pos[i][treasureSet]) continue;
                    new Float:distance = floatsqroot(floatpower(px - Treasure_Pos[i][treasurePos][0], 2.0) + floatpower(py - Treasure_Pos[i][treasurePos][1], 2.0) + floatpower(pz - Treasure_Pos[i][treasurePos][2], 2.0));
                    if(distance < best) best = distance, id_zone = i;
                }
                if(id_zone == -1)
                {
                    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"DetectorRadar\"]');");
                    executeEvent(playerid, 0, "window.executeEvent('event.detector-radar.setRadarLevel', '[0]');");
                    executeEvent(playerid, 0, "window.executeEvent('event.detector-radar.setBlinkingTime', '[1.399999]');");
                    return Treasure_Notify(playerid, "error", "??????", "????? ?????? ??????????", 2300);
                }
                pTemp[playerid][tCladId] = id_zone;
                pTemp[playerid][tZoneStats] = true;
                pTemp[playerid][tStatusClad] = 3;
                pTemp[playerid][tZoneClad][0] = CreateDynamicSphere(Treasure_Pos[id_zone][treasurePos][0], Treasure_Pos[id_zone][treasurePos][1], Treasure_Pos[id_zone][treasurePos][2], 2.0, -1, -1, playerid);
                pTemp[playerid][tZoneClad][1] = CreateDynamicSphere(Treasure_Pos[id_zone][treasurePos][0], Treasure_Pos[id_zone][treasurePos][1], Treasure_Pos[id_zone][treasurePos][2], 5.0, -1, -1, playerid);
            }
            executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"DetectorRadar\"]');");
            executeEvent(playerid, 0, "window.executeEvent('event.detector-radar.setRadarLevel', '[1]');");
            executeEvent(playerid, 0, "window.executeEvent('event.detector-radar.setBlinkingTime', '[0.699999]');");
            Treasure_LastRadarLevel[playerid] = 1;
        }
        case 1:
        {
            Treasure_InYard[playerid] = false;
            if(pTemp[playerid][tZoneStats]) Treasure_CloseRadar(playerid);
        }
        case 2:
        {
            if(!pTemp[playerid][tZoneStats] || !Treasure_InYard[playerid]) return 0;
            if(AksSlot[playerid][0][3] < 1205 || AksSlot[playerid][0][3] > 1207)
                return Treasure_Notify(playerid, "error", "??????", "??????? ???????? ??????", 2300);
            if(gettime() - Treasure_HourStamp >= 3600)
            {
                Treasure_HourStamp = gettime();
                Treasure_HourDigCount = 0;
                for(new i; i < sizeof(Treasure_Pos); i++) Treasure_Pos[i][treasureSet] = true;
            }
            if(Treasure_HourDigCount >= 120) return Treasure_Notify(playerid, "error", "??????", "????? ?????? ?? ???? ??? ????????", 2500);
            if(!Treasure_Pos[pTemp[playerid][tCladId]][treasureSet]) return Treasure_Notify(playerid, "error", "??????", "????? ?????? ??????????", 2300);
            for(new i; i < 5; i++)
            {
                new prize_index = random(sizeof(TreasurePrize));
                if(TreasurePrize[prize_index][MaxCount] > 1)
                {
                    TreasureIDPlayer[playerid][i] = TreasurePrize[prize_index][TreasureItem];
                    TreasureCountPlayer[playerid][i] = random(TreasurePrize[prize_index][MaxCount]) + 1;
                }
                else
                {
                    TreasureIDPlayer[playerid][i] = TreasurePrize[prize_index][TreasureItem];
                    TreasureCountPlayer[playerid][i] = 1;
                }
            }
            Treasure_Pos[pTemp[playerid][tCladId]][treasureSet] = false;
            Treasure_HourDigCount++;
            Treasure_ShowPrizeCatalog(playerid);
        }
        case 3:
        {
            if(!pTemp[playerid][tZoneStats] || !Treasure_InYard[playerid]) return 0;
            new Float:digRadius = Treasure_DetectorRadius(playerid);
            if(digRadius <= 0.0 || !Treasure_Pos[pTemp[playerid][tCladId]][treasureSet] || !IsPlayerInRangeOfPoint(playerid, digRadius, Treasure_Pos[pTemp[playerid][tCladId]][treasurePos][0], Treasure_Pos[pTemp[playerid][tCladId]][treasurePos][1], Treasure_Pos[pTemp[playerid][tCladId]][treasurePos][2]))
                return Treasure_Notify(playerid, "error", "??????", "????? ?????? ??????????", 2300);
            if(AksSlot[playerid][0][3] < 1205 || AksSlot[playerid][0][3] > 1207)
                return Treasure_Notify(playerid, "error", "??????", "??????? ???????? ??????", 2300);
            hidePlayerHud(playerid);
            executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([[]]));");
            executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"Excavations\"]');");
            cursorPlayer(playerid, 1, true);
        }
    }
    return 1;
}

stock Treasure_EquipmentChanged(playerid)
{
    if(Treasure_InYard[playerid] && AksSlot[playerid][0][2] >= 1201 && AksSlot[playerid][0][2] <= 1204)
        return TreasureFunction(playerid, 0);
    if(pTemp[playerid][tZoneStats]) return TreasureFunction(playerid, 1);
    return 1;
}

stock Treasure_OnPlayerUpdate(playerid)
{
    if(Treasure_InYard[playerid] && !IsPlayerInDynamicArea(playerid, gAreas[arClad])) return TreasureFunction(playerid, 1);
    if(!Treasure_InYard[playerid] || !pTemp[playerid][tZoneStats] || Treasure_View[playerid]) return 0;
    new tick = GetTickCount();
    if(tick - Treasure_LastRadarTick[playerid] < 250) return 0;
    Treasure_LastRadarTick[playerid] = tick;
    if(AksSlot[playerid][0][2] < 1201 || AksSlot[playerid][0][2] > 1204) return TreasureFunction(playerid, 1);
    new Float:px, Float:py, Float:pz, Float:best = 999999.0;
    new nearest = -1;
    GetPlayerPos(playerid, px, py, pz);
    for(new i; i < sizeof(Treasure_Pos); i++)
    {
        if(!Treasure_Pos[i][treasureSet]) continue;
        new Float:distance = floatsqroot(floatpower(px - Treasure_Pos[i][treasurePos][0], 2.0) + floatpower(py - Treasure_Pos[i][treasurePos][1], 2.0) + floatpower(pz - Treasure_Pos[i][treasurePos][2], 2.0));
        if(distance < best) best = distance, nearest = i;
    }
    if(nearest == -1)
    {
        if(Treasure_LastRadarLevel[playerid] != 0)
        {
            executeEvent(playerid, 0, "window.executeEvent('event.detector-radar.setRadarLevel', '[0]');");
            executeEvent(playerid, 0, "window.executeEvent('event.detector-radar.setBlinkingTime', '[1.399999]');");
            Treasure_LastRadarLevel[playerid] = 0;
        }
        return 1;
    }
    if(nearest != pTemp[playerid][tCladId])
    {
        for(new n; n < 2; n++)
        {
            if(IsValidDynamicArea(pTemp[playerid][tZoneClad][n])) DestroyDynamicArea(pTemp[playerid][tZoneClad][n]);
            pTemp[playerid][tZoneClad][n] = INVALID_STREAMER_ID;
        }
        pTemp[playerid][tCladId] = nearest;
        pTemp[playerid][tZoneClad][0] = CreateDynamicSphere(Treasure_Pos[nearest][treasurePos][0], Treasure_Pos[nearest][treasurePos][1], Treasure_Pos[nearest][treasurePos][2], 2.0, -1, -1, playerid);
        pTemp[playerid][tZoneClad][1] = CreateDynamicSphere(Treasure_Pos[nearest][treasurePos][0], Treasure_Pos[nearest][treasurePos][1], Treasure_Pos[nearest][treasurePos][2], 5.0, -1, -1, playerid);
    }
    new level, Float:blink, Float:radius = Treasure_DetectorRadius(playerid);
    if(radius <= 0.0) return TreasureFunction(playerid, 1);
    if(best <= radius * 0.25) level = 3, blink = 0.12;
    else if(best <= radius * 0.60) level = 2, blink = 0.30;
    else if(best <= radius) level = 1, blink = 0.70;
    else level = 0, blink = 1.399999;
    if(level != Treasure_LastRadarLevel[playerid])
    {
        executeEvent(playerid, 0, (str_f("window.executeEvent('event.detector-radar.setRadarLevel', '[%d]');", level)));
        executeEvent(playerid, 0, (str_f("window.executeEvent('event.detector-radar.setBlinkingTime', '[%.6f]');", blink)));
        Treasure_LastRadarLevel[playerid] = level;
    }
    return 1;
}

stock Treasure_OnPickup(playerid, pickupid)
{
    if(pickupid == Treasure_GalaktionPickup)
    {
        executeEvent(playerid, 0, "window.executeEvent('hud.interactionButton.initializeTitle', '[\"ALT\",\"??????????\"]');");
        return 1;
    }
    if(pickupid == Treasure_ExchangePickup)
    {
        executeEvent(playerid, 0, "window.executeEvent('hud.interactionButton.initializeTitle', '[\"ALT\",\"????????\"]');");
        return 1;
    }
    return 0;
}

stock Treasure_OnKeyStateChange(playerid, newkeys, oldkeys)
{
    if((newkeys & KEY_NO) && !(oldkeys & KEY_NO) && pTemp[playerid][tZoneStats])
    {
        TreasureFunction(playerid, 1);
        if(AksSlot[playerid][0][2] >= 1201 && AksSlot[playerid][0][2] <= 1204) DeletePlayerAccessory(playerid, 2);
        return 1;
    }
    if((newkeys & PRESS_ALT) && !(oldkeys & PRESS_ALT) && GetPlayerInterior(playerid) == 0 && GetPlayerVirtualWorld(playerid) == 0)
    {
        if(IsPlayerInRangeOfPoint(playerid, 2.5, 722.6191, -1011.5609, 32.7040))
        {
            SPD(playerid, 319, DIALOG_STYLE_LIST, "{F15F2C}????? ?????????????", "?????? ???????????\n??????", "?????", "???????");
            return 1;
        }
        if(IsPlayerInRangeOfPoint(playerid, 2.5, 719.2059, -1005.6346, 32.9513))
        {
            Treasure_ShowExchange(playerid);
            return 1;
        }
    }
    return 0;
}

stock Treasure_OnSpawn(playerid)
{
    Treasure_View[playerid] = 0;
    Treasure_SelectedPrize[playerid] = -1;
    Treasure_ExchangeItem[playerid] = -1;
    Treasure_HelpPage[playerid] = 0;
    Treasure_InYard[playerid] = false;
    if(pTemp[playerid][tAuthorized] && PI[playerid][pID] > 0)
        mysql_tquery(mysql, (str_f("SELECT `dug` FROM `treasure_player` WHERE `account_id`=%d LIMIT 1", PI[playerid][pID])), "Treasure_LoadData", "ii", playerid, PI[playerid][pID]);
    if(GetPlayerInterior(playerid) == 0 && GetPlayerVirtualWorld(playerid) == 0 && AksSlot[playerid][0][2] >= 1201 && AksSlot[playerid][0][2] <= 1204)
    {
        if(IsPlayerInDynamicArea(playerid, gAreas[arClad])) TreasureFunction(playerid, 0);
    }
    return 1;
}

stock Treasure_OnDisconnect(playerid)
{
    if(pTemp[playerid][tZoneStats]) Treasure_CloseRadar(playerid);
    Treasure_DigCount[playerid] = 0;
    Treasure_Loaded[playerid] = false;
    Treasure_View[playerid] = 0;
    Treasure_InYard[playerid] = false;
    return 1;
}

stock Treasure_HandleDialog(playerid, dialogid, response, listitem, const inputtext[])
{
    if(dialogid == 319)
    {
        if(!response) return 1;
        if(listitem == 0) Treasure_ShowTools(playerid);
        else Treasure_ShowHelp(playerid);
        return 1;
    }
    if(dialogid == 320)
    {
        if(response) Treasure_BuyTool(playerid, listitem);
        return 1;
    }
    if(dialogid == 321)
    {
        if(response) Treasure_ShowHelpPage(playerid, listitem);
        return 1;
    }
    if(dialogid == 322)
    {
        Treasure_ShowHelp(playerid);
        return 1;
    }
    if(dialogid == 1347 && Treasure_View[playerid] == 2 && Treasure_ExchangeItem[playerid] >= 0)
    {
        new itemid = Treasure_ExchangeItem[playerid], price = Treasure_ExchangePrices[Treasure_SelectedPrize[playerid]];
        Treasure_View[playerid] = 0;
        Treasure_ExchangeItem[playerid] = -1;
        if(!response) return 1;
        if(GetCount(playerid, 1209) < price) return Treasure_Notify(playerid, "error", "??????", "???????????? ???????? R-Cola", 2500);
        if(!AddItem(playerid, itemid, 1)) return Treasure_Notify(playerid, "error", "??????", "???????????? ????? ? ?????????", 2500);
        DeleteItem(playerid, 1209, price);
        SaveInventory(playerid);
        Treasure_Notify(playerid, "succeeded", "???????", (str_f("?? ????????? %s", ItemsInfo[itemid][itemName])), 4000);
        return 1;
    }
    return 0;
}

stock Treasure_HandleCef(playerid, const text[])
{
    if(!strcmp(text, "excavations.successfulSpaceClick", true))
    {
        if(TreasureFunction(playerid, 2)) return 1;
        return 1;
    }
    if(!strcmp(text, "onActiveViewChanged|null", true))
    {
        if(Treasure_View[playerid] == 1 || Treasure_View[playerid] == 2)
        {
            if(Treasure_View[playerid] == 1 && pTemp[playerid][tCladId] >= 0 && pTemp[playerid][tCladId] < sizeof(Treasure_Pos) && !Treasure_Pos[pTemp[playerid][tCladId]][treasureSet])
            {
                Treasure_Pos[pTemp[playerid][tCladId]][treasureSet] = true;
                if(Treasure_HourDigCount > 0) Treasure_HourDigCount--;
            }
            Treasure_View[playerid] = 0;
            ShowTypeOpen[playerid] = 0;
            executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
            showPlayerHud(playerid);
        }
        return 0;
    }
    if(!strcmp(text, "mountain.testDrive.selectVehicle|", true, 33))
    {
        new separator = strfind(text, "|", true), selected = separator == -1 ? -1 : strval(text[separator + 1]);
        if(selected < 0) return 1;
        if(Treasure_View[playerid] == 1)
        {
            if(selected >= 5 || TreasureIDPlayer[playerid][selected] < 0 || TreasureIDPlayer[playerid][selected] >= sizeof(ItemsInfo)) return 1;
            new itemid = TreasureIDPlayer[playerid][selected], amount = TreasureCountPlayer[playerid][selected];
            if(!AddItem(playerid, itemid, amount))
            {
                Treasure_Pos[pTemp[playerid][tCladId]][treasureSet] = true;
                if(Treasure_HourDigCount > 0) Treasure_HourDigCount--;
                return Treasure_Notify(playerid, "error", "??????", "???????????? ????? ? ?????????. ???? ?????????", 3000);
            }
            Treasure_DigCount[playerid]++;
            Treasure_SaveProgress(playerid);
            Treasure_Notify(playerid, "succeeded", "???????", (str_f("?? ??????? ??????? ?? ????? %s", ItemsInfo[itemid][itemName])), 5400);
            SaveInventory(playerid);
            for(new i; i < 5; i++) TreasureIDPlayer[playerid][i] = -1, TreasureCountPlayer[playerid][i] = 0;
            Treasure_CloseRadar(playerid);
            if(Treasure_InYard[playerid] && AksSlot[playerid][0][2] >= 1201 && AksSlot[playerid][0][2] <= 1204) TreasureFunction(playerid, 0);
            return 1;
        }
        if(Treasure_View[playerid] == 2)
        {
            if(selected >= sizeof(Treasure_ExchangeItems)) return 1;
            Treasure_SelectedPrize[playerid] = selected;
            Treasure_ExchangeItem[playerid] = Treasure_ExchangeItems[selected];
            new itemid = Treasure_ExchangeItem[playerid];
            new slot = ItemsInfo[itemid][itemAccesotySlot];
            new body[700];
            format(body, sizeof(body), "{FFFFFF}???????: {FDCF28}%s{FFFFFF}\n\n?????????????? ???????? ????????? ?? ???? ?????????.\n\n{FFFFFF}???? ??????????: {3CE564}%d\n{FFFFFF}????: {3CE564}%d R-Cola\n\n{FFFFFF}?? ????????????? ?????? ?????? ???? ????????", ItemsInfo[itemid][itemName], slot, Treasure_ExchangePrices[selected]);
            SPD(playerid, 1347, DIALOG_STYLE_MSGBOX, "{F15F2C}?????????????", body, "?????", "???????");
            return 1;
        }
        return 0;
    }
    return 0;
}

cmd:gotoklad(playerid)
{
    if(PI[playerid][pAdmin] < 1) return 1;
    new found = -1;
    for(new i; i < sizeof(Treasure_Pos); i++)
        if(Treasure_Pos[i][treasureSet]) { found = i; break; }
    if(found == -1) return SCM(playerid, COLOR_RED, "?????? ?? ?????? ??? ????????? ??????.");
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerInterior(playerid, 0);
    UpdatePlayerPos(playerid, Treasure_Pos[found][treasurePos][0], Treasure_Pos[found][treasurePos][1], Treasure_Pos[found][treasurePos][2], 0.0);
    SetCameraBehindPlayer(playerid);
    return 1;
}
