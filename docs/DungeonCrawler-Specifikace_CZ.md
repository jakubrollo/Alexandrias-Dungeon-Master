## Obecný popis:
Rogue-like Dungeon Crawler ve stylu top-down zobrazovaný v konzoli.

## Herní Mechaniky:
### Generování úrovní:
Každá úroveň obsahuje různé typy místností, chodeb (a možná překážek).

### Inventářový systém:
Hráč disponuje několika políčky pro skladování předmětů. Předměty, hlavně tedy zbraně a brnění, mají různé vlastnosti (např. zvyšují ATK nebo DEF). Bude možné nahradit např. zbraň za novou, ale pravděpodobně nebude možné skladovat více předmětů jednoho typu.

### Soubojový systém:
Hráč provede útok stisknutím určeného tlačítka, když stojí vedle nepřítele. 

Nepřátelé budou mít také schopnost automaticky útočit na hráče.

- **Zdraví (HP):** Udává, kolik zranění hráč a nepřítel mohou přijmout před smrtí.
- **Útok (ATK):** Určuje sílu hráčova útoku.
- **Obrana (DEF):** Sníží poškození, které hráč přijme.

 Po každém útoku se vypočítá poškození na základě síly útoku a obrany postav. Zranění se odečte z HP postavy. 

Po zabití nepřítele může dojít k tomu, že z něj "vypadne" náhodný předmět, který bude moci hráč sebrat.
 
 **Smrt:** Pokud HP hráči klesne na nulu nebo nižší, hráč umře a zobrazí se nabídka možnosti opakování hry.

## Uživatelské Rozhraní:

**Hlavní Menu:**

- Nová hra, Načíst hru, Ukončit.

**Pauza:**

- Menší menu, které lze zavolat během hraní.
- Uložení hry, Návrat do menu.

**Save/Load:**

- Ukládání a načítání stavu hry do souborů (level + stav hráče).

**Herní obrazovka:**
- Většinu bude zakrývat pohled ze shora na mapu a hráče.
- Statistiky postavy bude možné vidět pod mapou a inventář nejspíše taky, připadně inventář se otevře po stisknuntí nějaké klávesy.


## Ovládání:
Hráč bude ovládat postavu pomocí klávesnice. Zde jsou základní ovládací prvky:

- **Pohyb:**
  - Šipky nahoru, dolů, doleva, doprava umožní hráči pohybovat se po úrovni.

- **Útok:**
  - Stisknutím určeného tlačítka hráč provede útok na nepřítele, pokud stojí vedle něj.

- **Interakce:**
  - Klávesa pro interakci např. sbírání předmětů nebo jiným akcím v herním světě.

- **Pauza:**
  - Stisknutím klávesy pro pauzu se zobrazí menší menu s možností uložení hry a návratu do hlavního menu. (Orientace v menu nejspíše také pomocí šipek)



