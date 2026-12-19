local function generate(goal, other)
    local level = {}
    local floor_maker = {{x = 0, y = 0, dir = math.random(4) - 1}}

    repeat
        for _, i in pairs(floor_maker) do

        end
    until table_size(level) <= goal

    return level
end

return {
    generate = generate
}