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
new Text3D:Treasure_GalaktionLabel = Text3D:INVALID_3DTEXT_ID;
new Text3D:Treasure_ExchangeLabel = Text3D:INVALID_3DTEXT_ID;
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
    Treasure_GalaktionLabel = CreateDynamic3DTextLabel("Ãàëàêòèîí\n{D3D3D3}Ïðîäàâåö", 0xC7AB65FF, 722.6191, -1011.5609, 32.7040, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0);
    Treasure_ExchangeLabel = CreateDynamic3DTextLabel("[ Îáìåííèê ]\n\n{FFFFFF}Çäåñü ìîæíî îáìåíÿòü êðûøêè íà ïîäàðêè", 0x73B461FF, 719.2059, -1005.6346, 32.9513, 8.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0);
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
    format(body, sizeof(body), "{959595}Íàèìåíîâàíèå òîâàðà\t{959595}Îïûò êëàäîèñêàòåëÿ\t{959595}Êðûøå÷êè R-Cola\t{959595}Öåíà\n{FFFFFF}Ëîïàòà êëàññè÷åñêàÿ\t{97CD7C}-\t{97CD7C}-\t{97CD7C}8000 ðóá.\n{FFFFFF}Ëîïàòà ïðîôåññèîíàëüíàÿ\t{97CD7C}îò 5 óðîâíÿ\t{97CD7C}50000 øò.\t{97CD7C}-\n{FFFFFF}Ëîïàòà çîëîòîèñêàòåëÿ\t{97CD7C}îò 10 óðîâíÿ\t{97CD7C}100000 øò.\t{97CD7C}-\n{FFFFFF}Ìåòàëëîèñêàòåëü êëàññè÷åñêèé\t{97CD7C}-\t{97CD7C}-\t{97CD7C}10000 ðóá.\n{FFFFFF}Ìåòàëëîèñêàòåëü óëó÷øåííûé\t{97CD7C}îò 3 óðîâíÿ\t{97CD7C}5000 øò.\t{97CD7C}-\n{FFFFFF}Ìåòàëëîèñêàòåëü ïðîôåññèîíàëüíûé\t{97CD7C}îò 5 óðîâíÿ\t{97CD7C}10000 øò.\t{97CD7C}-\n{FFFFFF}Ìåòàëëîèñêàòåëü âîåííûé\t{97CD7C}îò 10 óðîâíÿ\t{97CD7C}15000 øò.\t{97CD7C}-");
    SPD(playerid, 320, DIALOG_STYLE_TABLIST_HEADERS, (str_f("{F15F2C}Ëàâêà (Âàø óðîâåíü %d)", level)), body, "Êóïèòü", "Íàçàä");
    return 1;
}

stock Treasure_ShowHelp(playerid)
{
    SPD(playerid, 321, DIALOG_STYLE_LIST, "{F15F2C}Ëàâêà êëàäîèñêàòåëÿ > Ïîìîùü", "×åì îòëè÷àþòñÿ ëîïàòû?\n×åì îòëè÷àþòñÿ ìåòàëëîèñêàòåëè?\nÇà÷åì íóæíû êðûøå÷êè R-Cola?\nÊàê ïðîêà÷àòü óðîâåíü êëàäîèñêàòåëÿ?\nÃäå èñêàòü êëàäû?\n×òî ìîæíî îòêîïàòü?", "Äàëåå", "Çàêðûòü");
    return 1;
}

stock Treasure_ShowHelpPage(playerid, page)
{
    new title[96], body[1500];
    switch(page)
    {
        case 0:
        {
            title = "{F15F2C}Êëàäîèñêàòåëü > ïîìîùü";
            body = "{73B461}[ ×åì îòëè÷àþòñÿ ëîïàòû? ]{FFFFFF}\n\n{FDCF28}Ëîïàòà êëàññè÷åñêàÿ{FFFFFF}\nÁàçîâàÿ ëîïàòà áåç áîíóñà ê êîëè÷åñòâó íàãðàä.\n\n{FDCF28}Ëîïàòà ïðîôåññèîíàëüíàÿ{FFFFFF}\n×àùå íàõîäèò ïðåäìåòû â ñëîòàõ 4–5. Ìîæåò óäâîèòü êîëè÷åñòâî ñòàêàþùèõñÿ íàãðàä.\n\n{FDCF28}Ëîïàòà çîëîòîèñêàòåëÿ è Ìîãèëüíàÿ ëîïàòà{FFFFFF}\n×àùå íàõîäÿò ïðåäìåòû è ÷åðòåæè â ñëîòàõ 4–5. Ìîãóò óâåëè÷èòü êîëè÷åñòâî ñòàêàþùèõñÿ íàãðàä â 2, 3 èëè 5 ðàç.\n\n{FDCF28}Ëåãåíäàðíûé êëàä ìîæíî íàéòè òîëüêî ñ Ëîïàòîé çîëîòîèñêàòåëÿ èëè Ìîãèëüíîé ëîïàòîé.";
        }
        case 1:
        {
            title = "{F15F2C}Êëàäîèñêàòåëü > ïîìîùü";
            body = "{73B461}[ ×åì îòëè÷àþòñÿ ìåòàëëîèñêàòåëè? ]{FFFFFF}\n\n{FDCF28}Ìåòàëëîèñêàòåëü êëàññè÷åñêèé{FFFFFF}\nÐàäèóñ êîïêè — 1.0 ì. Áîíóñ ê øàíñó ïðåäìåòà â ñëîòàõ 4–5 — +0%.\n\n{FDCF28}Ìåòàëëîèñêàòåëü óëó÷øåííûé{FFFFFF}\nÐàäèóñ êîïêè — 1.0 ì. Áîíóñ ê øàíñó ïðåäìåòà â ñëîòàõ 4–5 — +3%.\n\n{FDCF28}Ìåòàëëîèñêàòåëü ïðîôåññèîíàëüíûé{FFFFFF}\nÐàäèóñ êîïêè — 2.0 ì. Áîíóñ ê øàíñó ïðåäìåòà â ñëîòàõ 4–5 — +5%.\n\n{FDCF28}Ìåòàëëîèñêàòåëü âîåííûé{FFFFFF}\nÐàäèóñ êîïêè — 3.5 ì. Áîíóñ ê øàíñó ïðåäìåòà â ñëîòàõ 4–5 — +7%.\n\n{FDCF28}Õýëëîóèíñêèé, àòîìíûé è äåìîíè÷åñêèå ìåòàëëîèñêàòåëè{FFFFFF}\nÐàäèóñ êîïêè — 2.0 ì. Áîíóñ ê øàíñó ïðåäìåòà â ñëîòàõ 4–5 — +7%.\n\n{FDCF28}Áîíóñû äåìîíè÷åñêèõ ìåòàëëîèñêàòåëåé çàâèñÿò îò öâåòà. Äâîéíàÿ íàãðàäà íå ïåðåìíîæàåòñÿ ñ äðóãèìè ìíîæèòåëÿìè — ïðèìåíÿåòñÿ áîëüøèé.";
        }
        case 2:
        {
            title = "{F15F2C}Êëàäîèñêàòåëü > ïîìîùü";
            body = "{73B461}[ ×òî òàêîå êðûøå÷êè R-Cola? ]{FFFFFF}\n\nÝòî îñîáàÿ âàëþòà íà ýòîé ñâàëêå, çà êîòîðóþ ïðîäàâåö ïðåäëàãàåò óëó÷øåííûå èíñòðóìåíòû äëÿ ïîèñêà. Ñ íèìè ïîÿâëÿåòñÿ âîçìîæíîñòü íàéòè áîëåå öåííûå ïðèçû. Åñëè îíè íå íóæíû, èõ ìîæíî ïðîäàòü äðóãèì èãðîêàì.";
        }
        case 3:
        {
            title = "{F15F2C}Íàâûê êëàäîèñêàòåëÿ";
            format(body, sizeof(body), "{73B461}[ Êàê ïðîêà÷àòü óðîâåíü êëàäîèñêàòåëÿ? ]{FFFFFF}\n\n×òîáû ïðîêà÷àòü óðîâåíü, íåîáõîäèìî âûêàïûâàòü êëàäû.\n\n1 óðîâåíü — ñ ñàìîãî íà÷àëà.\n2 óðîâåíü — 100 êëàäîâ.\n3 óðîâåíü — 110 êëàäîâ.\n4 óðîâåíü — 120 êëàäîâ.\n5 óðîâåíü — 130 êëàäîâ.\n6 óðîâåíü — 140 êëàäîâ.\n7 óðîâåíü — 150 êëàäîâ.\n8 óðîâåíü — 160 êëàäîâ.\n9 óðîâåíü — 170 êëàäîâ.\n10 óðîâåíü — 180 êëàäîâ.\n\n{73B461}Âàø òåêóùèé óðîâåíü:{FFFFFF} %d\n{73B461}Êîëè÷åñòâî âûêîïàííûõ êëàäîâ:{FFFFFF} %d\n\n{CCCCCC}Êàæäûé óðîâåíü äîáàâëÿåò +1%% ê áàçîâîìó øàíñó îñîáûõ êëàäîâ.", Treasure_Level(playerid), Treasure_DigCount[playerid]);
        }
        case 4:
        {
            title = "{F15F2C}Êëàäîèñêàòåëü > ïîìîùü";
            body = "{73B461}[ Ãäå èñêàòü êëàäû? ]{FFFFFF}\n\nÐàáî÷àÿ ïëîùàäêà íàõîäèòñÿ íà ñâàëêå çà ãîðîäîì. Ìåòàëëîèñêàòåëü ðàáîòàåò òîëüêî íà òåððèòîðèè êëàäîèñêàòåëÿ. Íàäåíüòå ìåòàëëîèñêàòåëü è ëîïàòó, äîæäèòåñü ñèãíàëà ðàäàðà è íàæìèòå F âîçëå îáíàðóæåííîãî ìåñòà.";
        }
        case 5:
        {
            title = "{F15F2C}Êëàäîèñêàòåëü > ïîìîùü";
            body = "{73B461}[ ×òî ìîæíî îòêîïàòü? ]{FFFFFF}\n\nÏîä çåìëåé âñòðå÷àþòñÿ ïðåäìåòû, ýëåìåíòû îäåæäû, àêñåññóàðû, êðûøå÷êè R-Cola è ðåäêèå óíèêàëüíûå íàãðàäû. Ñïèñîê íàãðàä ôîðìèðóåòñÿ ñåðâåðîì ïðè ðàñêîïêå.";
        }
    }
    SPD(playerid, 322, DIALOG_STYLE_MSGBOX, title, body, "Íàçàä", "");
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
        return Treasure_Notify(playerid, "error", "Îøèáêà", "Íåäîñòàòî÷íûé óðîâåíü íàâûêà êëàäîèñêàòåëÿ", 2500);
    if(cash && PI[playerid][pMoney] < cash) return Treasure_Notify(playerid, "error", "Îøèáêà", "Íåäîñòàòî÷íî äåíåã", 2500);
    if(caps && GetCount(playerid, 1209) < caps) return Treasure_Notify(playerid, "error", "Îøèáêà", "Íåäîñòàòî÷íî êðûøå÷åê R-Cola", 2500);
    if(!AddItem(playerid, itemid, 1)) return Treasure_Notify(playerid, "error", "Îøèáêà", "Íåäîñòàòî÷íî ìåñòà â èíâåíòàðå", 2500);
    if(cash) GiveMoney(playerid, -cash);
    if(caps) DeleteItem(playerid, 1209, caps);
    SaveInventory(playerid);
    Treasure_Notify(playerid, "succeeded", "Óñïåøíî", (str_f("Âû óñïåøíî ïðèîáðåëè %s", ItemsInfo[itemid][itemName])), 4000);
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
    executeEvent(playerid, 0, "window.executeEvent('event.mountain.testDrive.initializeText', '[{\"title\":\"Îáìåííèê\",\"desc\":\"Îáìåíèâàéòå êðûøå÷êè íà ïîäàðêè\"}]');");
    executeEvent(playerid, 0, (str_f("window.executeEvent('event.mountain.testDrive.addVehicles', '[[%s]]');", json)));
    return 1;
}

stock Treasure_ShowPrizeCatalog(playerid)
{
    new json[1600], entry[200];
    json[0] = EOS;
    for(new i; i < 5; i++)
    {
        new itemid = TreasureIDPlayer[playerid][i];
        if(itemid < 0 || itemid >= sizeof(ItemsInfo)) continue;
        format(entry, sizeof(entry), "{\"id\":%d,\"title\":\"%s\",\"img\":\"%d.webp\",\"price\":0,\"currency\":\"Ïðèç\"}%s", i, ItemsInfo[itemid][itemName], ItemsInfo[itemid][itemModel], i == 4 ? "" : ",");
        strcat(json, entry, sizeof(json));
    }
    Treasure_View[playerid] = 1;
    ShowTypeOpen[playerid] = 10;
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([[]]));");
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"ShopCatalog\"]');");
    cursorPlayer(playerid, 1, true);
    hidePlayerHud(playerid);
    executeEvent(playerid, 0, "window.executeEvent('event.mountain.testDrive.initializeText', '[{\"title\":\"Êëàä\",\"desc\":\"Ñîäåðæèìîå êëàäà\"}]');");
    executeEvent(playerid, 0, (str_f("window.executeEvent('event.mountain.testDrive.addVehicles', '[[%s]]');", json)));
    return 1;
}

stock TreasureFunction(playerid, id_function, id = 0)
{
    switch(id_function)
    {
        case 0:
        {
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
                    return Treasure_Notify(playerid, "error", "Îøèáêà", "Çäåñü íå÷åãî âûêàïûâàòü", 2300);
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
                return Treasure_Notify(playerid, "error", "Îøèáêà", "Ñíà÷àëà íàäåíüòå ëîïàòó", 2300);
            if(gettime() - Treasure_HourStamp >= 3600)
            {
                Treasure_HourStamp = gettime();
                Treasure_HourDigCount = 0;
                for(new i; i < sizeof(Treasure_Pos); i++) Treasure_Pos[i][treasureSet] = true;
            }
            if(Treasure_HourDigCount >= 120) return Treasure_Notify(playerid, "error", "Îøèáêà", "Ëèìèò êëàäîâ íà ýòîò ÷àñ èñ÷åðïàí", 2500);
            if(!Treasure_Pos[pTemp[playerid][tCladId]][treasureSet]) return Treasure_Notify(playerid, "error", "Îøèáêà", "Çäåñü íå÷åãî âûêàïûâàòü", 2300);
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
            if(!Treasure_Pos[pTemp[playerid][tCladId]][treasureSet] || !IsPlayerInRangeOfPoint(playerid, 2.0, Treasure_Pos[pTemp[playerid][tCladId]][treasurePos][0], Treasure_Pos[pTemp[playerid][tCladId]][treasurePos][1], Treasure_Pos[pTemp[playerid][tCladId]][treasurePos][2]))
                return Treasure_Notify(playerid, "error", "Îøèáêà", "Çäåñü íå÷åãî âûêàïûâàòü", 2300);
            if(AksSlot[playerid][0][3] < 1205 || AksSlot[playerid][0][3] > 1207)
                return Treasure_Notify(playerid, "error", "Îøèáêà", "Ñíà÷àëà íàäåíüòå ëîïàòó", 2300);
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
    new level, Float:blink;
    if(best <= 2.0) level = 3, blink = 0.12;
    else if(best <= 5.0) level = 2, blink = 0.30;
    else if(best <= 12.0) level = 1, blink = 0.70;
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
        executeEvent(playerid, 0, "window.executeEvent('hud.interactionButton.initializeTitle', '[\"ALT\",\"Ïîãîâîðèòü\"]');");
        return 1;
    }
    if(pickupid == Treasure_ExchangePickup)
    {
        executeEvent(playerid, 0, "window.executeEvent('hud.interactionButton.initializeTitle', '[\"ALT\",\"Îáìåíÿòü\"]');");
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
            SPD(playerid, 319, DIALOG_STYLE_LIST, "{F15F2C}Ëàâêà êëàäîèñêàòåëÿ", "Êóïèòü èíñòðóìåíòû\nÏîìîùü", "Äàëåå", "Çàêðûòü");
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
        if(GetCount(playerid, 1209) < price) return Treasure_Notify(playerid, "error", "Îøèáêà", "Íåäîñòàòî÷íî êðûøå÷åê R-Cola", 2500);
        if(!AddItem(playerid, itemid, 1)) return Treasure_Notify(playerid, "error", "Îøèáêà", "Íåäîñòàòî÷íî ìåñòà â èíâåíòàðå", 2500);
        DeleteItem(playerid, 1209, price);
        SaveInventory(playerid);
        Treasure_Notify(playerid, "succeeded", "Óñïåøíî", (str_f("Âû ïðèîáðåëè %s", ItemsInfo[itemid][itemName])), 4000);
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
                return Treasure_Notify(playerid, "error", "Îøèáêà", "Íåäîñòàòî÷íî ìåñòà â èíâåíòàðå. Êëàä âîçâðàù¸í", 3000);
            }
            Treasure_DigCount[playerid]++;
            Treasure_SaveProgress(playerid);
            Treasure_Notify(playerid, "succeeded", "Óñïåøíî", (str_f("Âû óñïåøíî äîñòàëè èç êëàäà %s", ItemsInfo[itemid][itemName])), 5400);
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
            format(body, sizeof(body), "{FFFFFF}Ïðåäìåò: {FDCF28}%s{FFFFFF}\n\nÕàðàêòåðèñòèêè ïðåäìåòà çàãðóæåíû èç áàçû èíâåíòàðÿ.\n\n{FFFFFF}Ñëîò àêñåññóàðà: {3CE564}%d\n{FFFFFF}Öåíà: {3CE564}%d R-Cola\n\n{FFFFFF}Âû äåéñòâèòåëüíî õîòèòå êóïèòü ýòîò ïðåäìåò?", ItemsInfo[itemid][itemName], slot, Treasure_ExchangePrices[selected]);
            SPD(playerid, 1347, DIALOG_STYLE_MSGBOX, "{F15F2C}Ïîäòâåðæäåíèå", body, "Äàëåå", "Çàêðûòü");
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
    if(found == -1) return SCM(playerid, COLOR_RED, "Ñåé÷àñ íà ñâàëêå íåò ñâîáîäíûõ êëàäîâ.");
    SetPlayerVirtualWorld(playerid, 0);
    SetPlayerInterior(playerid, 0);
    UpdatePlayerPos(playerid, Treasure_Pos[found][treasurePos][0], Treasure_Pos[found][treasurePos][1], Treasure_Pos[found][treasurePos][2], 0.0);
    SetCameraBehindPlayer(playerid);
    return 1;
}
