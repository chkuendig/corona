-- Run with Lua 5.1 and zip/unzip, passing webPackageApp.lua and a fresh directory.
-- Load packager definitions without its build-time dependencies.
package.preload.lfs = function() return {} end
package.preload.json = function() return {} end
package.preload["socket.http"] = function() return {} end
dofile(assert(arg[1]))
local dir = assert(arg[2])
local archive
for i = 1, math.huge do
    local name, value = debug.getupvalue(webPackageApp, i)
    if not name then break end
    if name == "gzip" then archive = value; break end
end
assert(archive, "archive helper not found")

local function write(name, content)
    local f = assert(io.open(dir .. "/" .. name, "wb"))
    assert(f:write(content))
    assert(f:close())
end
local function exists(name)
    return file_exists(dir .. "/" .. name)
end
local function bundle(name)
    return archive(dir, name, {".js", ".wasm"}, name .. ".bin")
end

write("My Game.js", "js")
write("My Game.wasm", "wasm")
assert(not bundle("My Game"))
assert(exists("My Game.bin"))
assert(not exists("My Game.js") and not exists("My Game.wasm"))

write("Missing Game.js", "js")
assert(bundle("Missing Game"))
assert(exists("Missing Game.js") and not exists("Missing Game.bin"))

write("Failed Game.js", "js")
write("Failed Game.wasm", "wasm")
local execute = os.execute
os.execute = function() return 1 end
assert(bundle("Failed Game"))
os.execute = execute
assert(exists("Failed Game.js") and exists("Failed Game.wasm"))
print("PASS: archive filenames with spaces, missing input, failed archive")
