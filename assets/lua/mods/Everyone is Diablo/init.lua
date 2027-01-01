local events = require("devilutionx.events")
local monsters = require("devilutionx.monsters")

-- Every monster looks and sounds like Diablo, but keeps its own stats and speed.
-- Needs the full game data: Diablo is not part of the shareware version.
events.MonsterDataLoaded.add(function()
  monsters.disguiseAll("MT_DIABLO")
end)
