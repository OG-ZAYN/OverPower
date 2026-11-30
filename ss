-- ========================================================================= --
-- 👑 PROJECT: ZAYN LEGENDARY 3D OBJECT COLLECTION (ALL 15 OBJECTS - FIXED)  --
-- Hierarchy: ZAYN_LEGENDARY_OBJECTS -> 15 Modular Models                    --
-- Supports: R6 & R15 | Spawn / Idle / Special / Despawn | Live Switcher UI  --
-- ========================================================================= --

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local TweenService = game:GetService("TweenService")
local UserInputService = game:GetService("UserInputService")
local CoreGui = game:GetService("CoreGui")

local LocalPlayer = Players.LocalPlayer
local UI_PARENT = (gethui and gethui()) or CoreGui

-- Cleanup Old Instances
local oldGui = UI_PARENT:FindFirstChild("ZaynLegendaryCollectionUI")
if oldGui then oldGui:Destroy() end

local function getCharacterFolder(char)
    local folder = char:FindFirstChild("ZAYN_LEGENDARY_OBJECTS")
    if not folder then
        folder = Instance.new("Folder")
        folder.Name = "ZAYN_LEGENDARY_OBJECTS"
        folder.Parent = char
    end
    return folder
end

-- R6 & R15 Universal Limb Resolver
local function getLimb(char, limbType)
    if not char then return nil end
    if limbType == "Head" then
        return char:FindFirstChild("Head")
    elseif limbType == "UpperTorso" or limbType == "Back" then
        return char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso")
    elseif limbType == "LowerTorso" or limbType == "Waist" then
        return char:FindFirstChild("LowerTorso") or char:FindFirstChild("Torso")
    elseif limbType == "Root" then
        return char:FindFirstChild("HumanoidRootPart")
    elseif limbType == "RightHand" then
        return char:FindFirstChild("RightHand") or char:FindFirstChild("Right Arm")
    elseif limbType == "LeftHand" then
        return char:FindFirstChild("LeftHand") or char:FindFirstChild("Left Arm")
    elseif limbType == "RightUpperArm" then
        return char:FindFirstChild("RightUpperArm") or char:FindFirstChild("Right Arm")
    elseif limbType == "LeftUpperArm" then
        return char:FindFirstChild("LeftUpperArm") or char:FindFirstChild("Left Arm")
    elseif limbType == "RightLowerArm" then
        return char:FindFirstChild("RightLowerArm") or char:FindFirstChild("Right Arm")
    elseif limbType == "LeftLowerArm" then
        return char:FindFirstChild("LeftLowerArm") or char:FindFirstChild("Left Arm")
    end
    return char:FindFirstChild("HumanoidRootPart")
end

-- Core 3D Geometry Helpers
local function makePart(parent, name, shape, size, color, mat, refl, trans)
    local p = Instance.new("Part")
    p.Name = name
    p.Shape = shape or Enum.PartType.Block
    p.Size = size
    p.Color = color
    p.Material = mat or Enum.Material.Metal
    p.Reflectance = refl or 0.25
    p.Transparency = trans or 0
    p.CanCollide = false
    p.CanTouch = false
    p.CanQuery = false
    p.Massless = true
    p.CastShadow = false
    p.TopSurface = Enum.SurfaceType.Smooth
    p.BottomSurface = Enum.SurfaceType.Smooth
    p.Parent = parent
    return p
end

local function makeWedge(parent, name, size, color, mat, refl, trans)
    local w = Instance.new("WedgePart")
    w.Name = name
    w.Size = size
    w.Color = color
    w.Material = mat or Enum.Material.Metal
    w.Reflectance = refl or 0.3
    w.Transparency = trans or 0
    w.CanCollide = false
    w.CanTouch = false
    w.CanQuery = false
    w.Massless = true
    w.CastShadow = false
    w.TopSurface = Enum.SurfaceType.Smooth
    w.BottomSurface = Enum.SurfaceType.Smooth
    w.Parent = parent
    return w
end

-- FIXED WELD FUNCTION
local function weld(p0, p1, c0)
    p1.CFrame = p0.CFrame * (c0 or CFrame.new())
    local w = Instance.new("Weld")
    w.Part0 = p0
    w.Part1 = p1
    w.C0 = c0 or CFrame.new()
    w.Parent = p1
    return w
end

local function makeHollowRing(parent, axis, name, radius, width, thick, segs, color, mat, trans)
    local step = (2 * math.pi) / segs
    local chord = 2 * radius * math.sin(step * 0.5) + 0.02
    local parts = {}
    for i = 1, segs do
        local ang = (i - 1) * step
        local seg = makePart(parent, name .. "_" .. i, Enum.PartType.Block, Vector3.new(width, chord, thick), color, mat or Enum.Material.Metal, 0.3, trans or 0)
        weld(axis, seg, CFrame.Angles(0, 0, ang) * CFrame.new(radius, 0, 0))
        table.insert(parts, seg)
    end
    return parts
end

local function addLight(parent, color, range, brightness)
    local l = Instance.new("PointLight")
    l.Color = color
    l.Range = range or 10
    l.Brightness = brightness or 1.8
    l.Parent = parent
    return l
end

local function addParticles(parent, color1, color2, rate, sizeStart, speedMin, speedMax, lifeMin, lifeMax)
    local pe = Instance.new("ParticleEmitter")
    pe.Texture = "rbxassetid://243660364"
    pe.Color = ColorSequence.new({
        ColorSequenceKeypoint.new(0, color1),
        ColorSequenceKeypoint.new(1, color2 or color1)
    })
    pe.Size = NumberSequence.new({
        NumberSequenceKeypoint.new(0, sizeStart or 0.2),
        NumberSequenceKeypoint.new(1, 0)
    })
    pe.Transparency = NumberSequence.new({
        NumberSequenceKeypoint.new(0, 0.1),
        NumberSequenceKeypoint.new(1, 1)
    })
    pe.Rate = rate or 15
    pe.Speed = NumberRange.new(speedMin or 1, speedMax or 2.5)
    pe.Lifetime = NumberRange.new(lifeMin or 0.5, lifeMax or 1.1)
    pe.SpreadAngle = Vector2.new(180, 180)
    pe.LightEmission = 1
    pe.Parent = parent
    return pe
end

local function burstParticles(parent, color, count)
    if not parent then return end
    local pe = addParticles(parent, color, Color3.fromRGB(255, 255, 255), 0, 0.35, 4, 8, 0.4, 0.8)
    pe:Emit(count or 28)
    task.delay(1.0, function() if pe and pe.Parent then pe:Destroy() end end)
end

-- Palette
local C = {
    Gold = Color3.fromRGB(255, 204, 55),
    BrightGold = Color3.fromRGB(255, 232, 125),
    AntiqueGold = Color3.fromRGB(175, 120, 22),
    Bronze = Color3.fromRGB(130, 82, 32),
    Silver = Color3.fromRGB(215, 222, 235),
    DarkSteel = Color3.fromRGB(55, 60, 72),
    BlackMetal = Color3.fromRGB(22, 24, 30),
    Sapphire = Color3.fromRGB(15, 70, 240),
    ElectricBlue = Color3.fromRGB(45, 185, 255),
    Cyan = Color3.fromRGB(0, 238, 255),
    Ruby = Color3.fromRGB(220, 20, 50),
    VelvetRed = Color3.fromRGB(115, 12, 24),
    Emerald = Color3.fromRGB(20, 210, 105),
    Purple = Color3.fromRGB(165, 65, 255),
    PinkGold = Color3.fromRGB(255, 185, 195),
    RosePink = Color3.fromRGB(255, 110, 160),
    Orange = Color3.fromRGB(255, 125, 20),
    DeepRed = Color3.fromRGB(190, 25, 15),
    YellowGlow = Color3.fromRGB(255, 238, 90),
    White = Color3.fromRGB(245, 250, 255)
}

-- Active Objects Registry
local ActiveObjects = {}

-- ========================================================================= --
-- 1. DIVINE TRISHUL – LEGENDARY TRIDENT (Height: 7 studs)
-- ========================================================================= --
local function Build_DivineTrishul(char)
    local torso = getLimb(char, "Back")
    if not torso then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "DivineTrishul"

    local pivot = makePart(model, "TrishulPivot", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), C.Gold, Enum.Material.Metal, 0, 1)
    local rootWeld = weld(torso, pivot, CFrame.new(0.6, 0.5, 0.9) * CFrame.Angles(0, 0, math.rad(-15)))

    local fShaft = Instance.new("Folder", model); fShaft.Name = "TrishulShaft"
    local fCenter = Instance.new("Folder", model); fCenter.Name = "CenterBlade"
    local fLeft = Instance.new("Folder", model); fLeft.Name = "LeftBlade"
    local fRight = Instance.new("Folder", model); fRight.Name = "RightBlade"
    local fRings = Instance.new("Folder", model); fRings.Name = "GoldRings"
    local fSapphire = Instance.new("Folder", model); fSapphire.Name = "Sapphire"
    local fEnergy = Instance.new("Folder", model); fEnergy.Name = "EnergyCore"

    local shaft = makePart(fShaft, "MainShaft", Enum.PartType.Cylinder, Vector3.new(5.5, 0.22, 0.22), C.Gold, Enum.Material.Metal, 0.35)
    weld(pivot, shaft, CFrame.new(0, -0.5, 0) * CFrame.Angles(0, 0, math.rad(90)))

    for i = 1, 7 do
        local yOff = -2.8 + (i * 0.72)
        local r = makePart(fRings, "ShaftRing_" .. i, Enum.PartType.Cylinder, Vector3.new(0.14, 0.30, 0.30), (i % 2 == 0) and C.AntiqueGold or C.BrightGold, Enum.Material.Metal, 0.4)
        weld(pivot, r, CFrame.new(0, yOff, 0) * CFrame.Angles(0, 0, math.rad(90)))
    end

    makeHollowRing(fRings, pivot, "CentralRing", 0.40, 0.10, 0.14, 16, C.Gold, Enum.Material.Metal)
    local sapphire = makePart(fSapphire, "RoyalSapphire", Enum.PartType.Ball, Vector3.new(0.38, 0.38, 0.26), C.Sapphire, Enum.Material.Glass, 0.65, 0.08)
    weld(pivot, sapphire, CFrame.new(0, 2.35, 0))

    local cL = makeWedge(fCenter, "CenterL", Vector3.new(0.12, 1.5, 0.18), C.BrightGold, Enum.Material.Metal, 0.45)
    weld(pivot, cL, CFrame.new(-0.09, 3.2, 0) * CFrame.Angles(0, math.rad(90), 0))
    local cR = makeWedge(fCenter, "CenterR", Vector3.new(0.12, 1.5, 0.18), C.Gold, Enum.Material.Metal, 0.45)
    weld(pivot, cR, CFrame.new(0.09, 3.2, 0) * CFrame.Angles(0, math.rad(-90), 0))
    local tipCenter = makePart(fEnergy, "TipCenter", Enum.PartType.Ball, Vector3.new(0.16, 0.16, 0.16), C.ElectricBlue, Enum.Material.Neon, 0, 0.15)
    weld(pivot, tipCenter, CFrame.new(0, 3.95, 0))

    local function buildSideProng(parentF, sign, namePrefix)
        local arm = makePart(parentF, namePrefix .. "_Arm", Enum.PartType.Block, Vector3.new(0.85, 0.18, 0.16), C.AntiqueGold, Enum.Material.Metal, 0.35)
        weld(pivot, arm, CFrame.new(sign * 0.45, 2.45, 0) * CFrame.Angles(0, 0, math.rad(sign * 22)))
        local bl = makeWedge(parentF, namePrefix .. "_Blade", Vector3.new(0.11, 1.15, 0.22), C.BrightGold, Enum.Material.Metal, 0.45)
        weld(pivot, bl, CFrame.new(sign * 0.85, 3.05, 0) * CFrame.Angles(0, math.rad(sign * -90), math.rad(sign * -8)))
        local tip = makePart(fEnergy, namePrefix .. "_Tip", Enum.PartType.Ball, Vector3.new(0.14, 0.14, 0.14), C.ElectricBlue, Enum.Material.Neon, 0, 0.15)
        weld(pivot, tip, CFrame.new(sign * 0.92, 3.62, 0))
        return tip
    end
    local tipLeft = buildSideProng(fLeft, -1, "Left")
    local tipRight = buildSideProng(fRight, 1, "Right")

    local energyNode = makePart(fEnergy, "ShaftEnergyPulse", Enum.PartType.Cylinder, Vector3.new(0.45, 0.27, 0.27), C.ElectricBlue, Enum.Material.Neon, 0, 0.1)
    local eWeld = weld(pivot, energyNode, CFrame.new(0, -2.5, 0) * CFrame.Angles(0, 0, math.rad(90)))

    addLight(sapphire, C.ElectricBlue, 12, 2.2)
    addParticles(sapphire, C.Gold, C.ElectricBlue, 18, 0.18, 1, 2.5, 0.4, 0.9)
    burstParticles(pivot, C.Gold, 35)

    local t = 0
    local specialTimer = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not torso.Parent then return end
        t += dt
        local hover = math.sin(t * 2.2) * 0.12
        local spinBonus = specialTimer > 0 and (specialTimer * 720) or 0
        if specialTimer > 0 then specialTimer = math.max(0, specialTimer - dt) end

        rootWeld.C0 = CFrame.new(0.6, 0.5 + hover, 0.95) * CFrame.Angles(0, math.rad(spinBonus), math.rad(-15))
        local travelY = -2.6 + ((t * 3.5) % 5.0)
        eWeld.C0 = CFrame.new(0, travelY, 0) * CFrame.Angles(0, 0, math.rad(90))

        local phase = math.floor(t * 4) % 3
        tipLeft.Transparency = (phase == 0) and 0 or 0.65
        tipCenter.Transparency = (phase == 1) and 0 or 0.65
        tipRight.Transparency = (phase == 2) and 0 or 0.65
    end)

    return {
        model = model,
        conn = conn,
        specialFn = function()
            specialTimer = 1.2
            burstParticles(tipCenter, C.ElectricBlue, 30)
        end,
        despawnFn = function()
            burstParticles(pivot, C.Gold, 35)
            model:Destroy()
        end
    }
end

-- ========================================================================= --
-- 2. PHOENIX WINGS – DIVINE FIRE WINGS (5x3 studs each, 3 feather layers)
-- ========================================================================= --
local function Build_PhoenixWings(char)
    local torso = getLimb(char, "Back")
    if not torso then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "PhoenixWings"

    local wingRoot = makePart(model, "WingRoot", Enum.PartType.Ball, Vector3.new(0.3, 0.3, 0.3), C.YellowGlow, Enum.Material.Neon, 0, 0.2)
    weld(torso, wingRoot, CFrame.new(0, 0.3, 0.65))

    local leftPivot = makePart(model, "LeftWingPivot", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), C.Orange, Enum.Material.Metal, 0, 1)
    local lWeld = weld(wingRoot, leftPivot, CFrame.new(-0.35, 0.1, 0))
    local rightPivot = makePart(model, "RightWingPivot", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), C.Orange, Enum.Material.Metal, 0, 1)
    local rWeld = weld(wingRoot, rightPivot, CFrame.new(0.35, 0.1, 0))

    local emitters = {}
    local function buildWingSide(sideName, axis, sign)
        local sideF = Instance.new("Folder", model); sideF.Name = sideName
        local layers = {
            { count = 9, len = 2.8, w = 0.34, z = 0.0, col = C.Orange, tipCol = C.YellowGlow, yBase = 1.2 },
            { count = 8, len = 2.1, w = 0.28, z = 0.14, col = C.Gold, tipCol = C.Orange, yBase = 0.5 },
            { count = 7, len = 1.4, w = 0.24, z = 0.26, col = C.DeepRed, tipCol = C.Gold, yBase = -0.2 }
        }
        for li, ly in ipairs(layers) do
            for i = 1, ly.count do
                local frac = (i - 1) / math.max(1, ly.count - 1)
                local spreadAng = math.rad(sign * (-55 + frac * 115))
                local dist = ly.len * 0.5 + 0.3
                local fPart = makeWedge(sideF, "Feather_L" .. li .. "_" .. i, Vector3.new(0.08, ly.len, ly.w), ly.col, Enum.Material.Metal, 0.35)
                weld(axis, fPart, CFrame.new(sign * (0.2 + frac * 0.6), ly.yBase - frac * 1.4, ly.z + frac * 0.35) * CFrame.Angles(0, math.rad(sign * -18), spreadAng) * CFrame.new(0, dist * 0.4, 0))

                local tip = makePart(sideF, "Tip_L" .. li .. "_" .. i, Enum.PartType.Ball, Vector3.new(0.12, 0.35, 0.14), ly.tipCol, Enum.Material.Neon, 0, 0.1)
                weld(fPart, tip, CFrame.new(0, ly.len * 0.45, 0))
                if li == 1 and i % 3 == 1 then
                    table.insert(emitters, addParticles(tip, C.YellowGlow, C.Orange, 12, 0.22, 1.5, 3, 0.35, 0.7))
                end
            end
        end
    end

    buildWingSide("LeftWing", leftPivot, -1)
    buildWingSide("RightWing", rightPivot, 1)
    addLight(wingRoot, C.Orange, 14, 2.4)
    burstParticles(wingRoot, C.Orange, 35)

    local t = 0
    local flapBoost = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not torso.Parent then return end
        t += dt
        if flapBoost > 0 then flapBoost = math.max(0, flapBoost - dt) end
        local speed = flapBoost > 0 and 8.5 or 3.2
        local amp = flapBoost > 0 and 38 or 18
        local flap = math.sin(t * speed) * amp

        lWeld.C0 = CFrame.new(-0.35, 0.1, 0) * CFrame.Angles(0, math.rad(22 + flap), 0)
        rWeld.C0 = CFrame.new(0.35, 0.1, 0) * CFrame.Angles(0, math.rad(-22 - flap), 0)
        for _, em in ipairs(emitters) do
            em.Rate = flapBoost > 0 and 35 or 12
        end
    end)

    return {
        model = model, conn = conn,
        specialFn = function() flapBoost = 2.0; burstParticles(wingRoot, C.YellowGlow, 40) end,
        despawnFn = function() burstParticles(wingRoot, C.Orange, 45); model:Destroy() end
    }
end

-- ========================================================================= --
-- 3. ROYAL CROWN – KING'S LEGENDARY CROWN (Dia: 2 studs, Height: 1.1 studs)
-- ========================================================================= --
local function Build_RoyalCrown(char)
    local head = getLimb(char, "Head")
    if not head then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "RoyalCrown"

    local pivot = makePart(model, "CrownPivot", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Gold, Enum.Material.Metal, 0, 1)
    local rootWeld = weld(head, pivot, CFrame.new(0, 0.95, 0))

    local velvet = makePart(model, "VelvetLining", Enum.PartType.Cylinder, Vector3.new(0.55, 1.72, 1.72), C.VelvetRed, Enum.Material.Fabric, 0)
    weld(pivot, velvet, CFrame.new(0, 0.15, 0) * CFrame.Angles(0, 0, math.rad(90)))

    local baseAxis = makePart(model, "CrownBaseAxis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Gold, Enum.Material.Metal, 0, 1)
    weld(pivot, baseAxis, CFrame.Angles(math.rad(90), 0, 0))
    makeHollowRing(model, baseAxis, "CrownBase", 0.95, 0.16, 0.28, 20, C.Gold, Enum.Material.Metal)

    local gems = {}
    for i = 1, 8 do
        local ang = math.rad((i - 1) * 45)
        local dir = CFrame.Angles(0, ang, 0)
        local peak = makeWedge(model, "CrownPeak_" .. i, Vector3.new(0.14, 0.72, 0.28), C.BrightGold, Enum.Material.Metal, 0.45)
        weld(pivot, peak, dir * CFrame.new(0, 0.45, -0.95) * CFrame.Angles(0, math.rad(90), 0))

        local orb = makePart(model, "PeakOrb_" .. i, Enum.PartType.Ball, Vector3.new(0.16, 0.16, 0.16), C.Gold, Enum.Material.Metal, 0.45)
        weld(pivot, orb, dir * CFrame.new(0, 0.85, -0.95))

        if i == 1 then
            local ruby = makePart(model, "MainRuby", Enum.PartType.Ball, Vector3.new(0.32, 0.38, 0.18), C.Ruby, Enum.Material.Neon, 0, 0.1)
            weld(pivot, ruby, dir * CFrame.new(0, 0.18, -1.03))
            table.insert(gems, ruby)
        else
            local gCol = (i % 2 == 0) and C.Sapphire or C.Emerald
            local sGem = makePart(model, "SideGem_" .. i, Enum.PartType.Ball, Vector3.new(0.18, 0.22, 0.14), gCol, Enum.Material.Neon, 0, 0.15)
            weld(pivot, sGem, dir * CFrame.new(0, 0.15, -1.02))
            table.insert(gems, sGem)
        end
    end

    addLight(pivot, C.Gold, 9, 1.6)
    addParticles(pivot, C.BrightGold, C.White, 12, 0.12, 0.5, 1.2, 0.5, 1.0)
    burstParticles(pivot, C.BrightGold, 25)

    local t = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not head.Parent then return end
        t += dt
        local descend = math.min(1, t * 2)
        local floatY = 0.82 + (1 - descend) * 1.2 + math.sin(t * 2.5) * 0.04
        rootWeld.C0 = CFrame.new(0, floatY, 0) * CFrame.Angles(0, math.rad(math.sin(t * 0.8) * 6), 0)
        local activeGem = (math.floor(t * 3) % #gems) + 1
        for idx, g in ipairs(gems) do
            g.Transparency = (idx == activeGem) and 0 or 0.35
        end
    end)

    return {
        model = model, conn = conn,
        specialFn = function() burstParticles(pivot, C.Ruby, 30) end,
        despawnFn = function() burstParticles(pivot, C.Gold, 30); model:Destroy() end
    }
end

-- ========================================================================= --
-- 4. MINI DRAGON – LEGENDARY COMPANION PET (2.5L x 1.1H x 3W)
-- ========================================================================= --
local function Build_MiniDragon(char)
    local root = getLimb(char, "Root")
    if not root then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "MiniDragon"

    local body = makePart(model, "DragonBody", Enum.PartType.Ball, Vector3.new(0.85, 0.75, 1.4), C.Sapphire, Enum.Material.Metal, 0.3)
    local rootWeld = weld(root, body, CFrame.new(2.6, 1.6, 1.2))

    local belly = makePart(model, "DragonBelly", Enum.PartType.Ball, Vector3.new(0.65, 0.45, 1.15), C.Silver, Enum.Material.Metal, 0.4)
    weld(body, belly, CFrame.new(0, -0.22, 0))

    local head = makePart(model, "DragonHead", Enum.PartType.Block, Vector3.new(0.6, 0.5, 0.65), C.Sapphire, Enum.Material.Metal, 0.3)
    weld(body, head, CFrame.new(0, 0.25, -0.85))
    for _, s in ipairs({-1, 1}) do
        local eye = makePart(model, "Eye_" .. s, Enum.PartType.Ball, Vector3.new(0.14, 0.14, 0.14), C.Purple, Enum.Material.Neon)
        weld(head, eye, CFrame.new(s * 0.26, 0.08, -0.26))
        local horn = makeWedge(model, "Horn_" .. s, Vector3.new(0.1, 0.45, 0.12), C.DarkSteel, Enum.Material.Metal, 0.4)
        weld(head, horn, CFrame.new(s * 0.2, 0.35, 0.15) * CFrame.Angles(math.rad(-25), 0, math.rad(s * -18)))
    end

    local lWing = makeWedge(model, "LeftWing", Vector3.new(0.08, 1.35, 0.85), C.ElectricBlue, Enum.Material.Glass, 0.3, 0.25)
    local lwWeld = weld(body, lWing, CFrame.new(-0.45, 0.2, 0) * CFrame.Angles(0, 0, math.rad(80)))
    local rWing = makeWedge(model, "RightWing", Vector3.new(0.08, 1.35, 0.85), C.ElectricBlue, Enum.Material.Glass, 0.3, 0.25)
    local rwWeld = weld(body, rWing, CFrame.new(0.45, 0.2, 0) * CFrame.Angles(0, 0, math.rad(-80)))

    local tailWelds = {}
    local prev = body
    for i = 1, 5 do
        local seg = makePart(model, "Tail_" .. i, Enum.PartType.Ball, Vector3.new(0.32 - i*0.04, 0.32 - i*0.04, 0.35), C.Cyan, Enum.Material.Metal, 0.35)
        table.insert(tailWelds, weld(prev, seg, CFrame.new(0, 0, i == 1 and 0.72 or 0.26)))
        prev = seg
    end

    addLight(body, C.ElectricBlue, 10, 1.8)
    addParticles(head, C.Cyan, C.Purple, 14, 0.16, 1, 2.5, 0.4, 0.8)
    burstParticles(body, C.Cyan, 25)

    local t, loopTimer = 0, 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not root.Parent then return end
        t += dt
        if loopTimer > 0 then loopTimer = math.max(0, loopTimer - dt) end
        local angle = loopTimer > 0 and (t * 4) or (math.sin(t * 0.6) * 0.4)
        local rad = loopTimer > 0 and 3.8 or 2.8
        local bx = math.cos(angle) * rad
        local bz = math.sin(angle) * rad
        rootWeld.C0 = CFrame.new(bx, 1.8 + math.sin(t * 3) * 0.25, bz) * CFrame.Angles(0, -angle, 0)

        local flap = math.sin(t * 9) * 28
        lwWeld.C0 = CFrame.new(-0.45, 0.2, 0) * CFrame.Angles(0, 0, math.rad(75 + flap))
        rwWeld.C0 = CFrame.new(0.45, 0.2, 0) * CFrame.Angles(0, 0, math.rad(-75 - flap))
        for i, tw in ipairs(tailWelds) do
            tw.C0 = CFrame.new(math.sin(t * 6 - i * 0.6) * 0.08, 0, i == 1 and 0.72 or 0.26)
        end
    end)

    return {
        model = model, conn = conn,
        specialFn = function() loopTimer = 2.5; burstParticles(head, C.Purple, 30) end,
        despawnFn = function() burstParticles(body, C.Cyan, 30); model:Destroy() end
    }
end

-- ========================================================================= --
-- 5. DIVINE ARMOR – LEGENDARY GOLDEN ARMOR (R6 & R15 Compatible)
-- ========================================================================= --
local function Build_DivineArmor(char)
    local uTorso = getLimb(char, "UpperTorso")
    local lTorso = getLimb(char, "LowerTorso")
    local lArm = getLimb(char, "LeftUpperArm")
    local rArm = getLimb(char, "RightUpperArm")
    local lFore = getLimb(char, "LeftLowerArm")
    local rFore = getLimb(char, "RightLowerArm")
    if not uTorso then return end

    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "DivineArmor"

    local chest = makePart(model, "ChestPlate", Enum.PartType.Block, Vector3.new(2.05, 1.45, 1.12), C.Gold, Enum.Material.Metal, 0.4)
    weld(uTorso, chest, CFrame.new(0, 0.05, 0))
    local emblem = makePart(model, "ChestEmblem", Enum.PartType.Ball, Vector3.new(0.52, 0.52, 0.22), C.Sapphire, Enum.Material.Neon, 0, 0.05)
    weld(chest, emblem, CFrame.new(0, 0.1, -0.54))
    local backPlate = makePart(model, "BackArmor", Enum.PartType.Block, Vector3.new(1.6, 1.2, 0.25), C.Bronze, Enum.Material.Metal, 0.35)
    weld(chest, backPlate, CFrame.new(0, 0.05, 0.58))

    if lTorso then
        local waist = makePart(model, "WaistArmor", Enum.PartType.Block, Vector3.new(2.08, 0.45, 1.14), C.BlackMetal, Enum.Material.Metal, 0.3)
        weld(lTorso, waist, CFrame.new(0, 0, 0))
        local beltGem = makePart(model, "WaistGem", Enum.PartType.Block, Vector3.new(0.45, 0.32, 0.18), C.Gold, Enum.Material.Metal, 0.45)
        weld(waist, beltGem, CFrame.new(0, 0, -0.55))
    end

    if lArm then
        local lSh = makePart(model, "LeftShoulderGuard", Enum.PartType.Ball, Vector3.new(1.25, 1.0, 1.25), C.Gold, Enum.Material.Metal, 0.45)
        weld(lArm, lSh, CFrame.new(-0.15, 0.35, 0))
    end
    if rArm then
        local rSh = makePart(model, "RightShoulderGuard", Enum.PartType.Ball, Vector3.new(1.25, 1.0, 1.25), C.Gold, Enum.Material.Metal, 0.45)
        weld(rArm, rSh, CFrame.new(0.15, 0.35, 0))
    end
    if lFore then
        local lFg = makePart(model, "LeftForearmGuard", Enum.PartType.Block, Vector3.new(1.06, 0.75, 1.06), C.Bronze, Enum.Material.Metal, 0.35)
        weld(lFore, lFg, CFrame.new(0, -0.1, 0))
    end
    if rFore then
        local rFg = makePart(model, "RightForearmGuard", Enum.PartType.Block, Vector3.new(1.06, 0.75, 1.06), C.Bronze, Enum.Material.Metal, 0.35)
        weld(rFore, rFg, CFrame.new(0, -0.1, 0))
    end

    local light = addLight(emblem, C.Cyan, 10, 2.0)
    addParticles(emblem, C.Cyan, C.Gold, 14, 0.15, 1, 2, 0.4, 0.8)
    burstParticles(chest, C.Gold, 30)

    local t = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not uTorso.Parent then return end
        t += dt
        light.Brightness = 1.8 + math.sin(t * 4) * 0.6
    end)

    return {
        model = model, conn = conn,
        specialFn = function() burstParticles(emblem, C.Cyan, 40) end,
        despawnFn = function() burstParticles(chest, C.Gold, 35); model:Destroy() end
    }
end

-- ========================================================================= --
-- 6. ENERGY ORB – MAGICAL POWER SPHERE (1.4 outer, 0.7 core, 3 rings, 6 crys)
-- ========================================================================= --
local function Build_EnergyOrb(char)
    local hand = getLimb(char, "RightHand")
    if not hand then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "EnergyOrb"

    local core = makePart(model, "OrbCore", Enum.PartType.Ball, Vector3.new(0.7, 0.7, 0.7), C.Cyan, Enum.Material.Neon)
    local rootWeld = weld(hand, core, CFrame.new(0, 1.1, 0))
    local shell = makePart(model, "OuterShell", Enum.PartType.Ball, Vector3.new(1.4, 1.4, 1.4), C.ElectricBlue, Enum.Material.Glass, 0.4, 0.55)
    weld(core, shell)

    local rAxes = {}
    for i = 1, 3 do
        local ax = makePart(model, "RingAxis_" .. i, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Silver, Enum.Material.Metal, 0, 1)
        table.insert(rAxes, weld(core, ax))
        makeHollowRing(model, ax, "Ring" .. i, 0.85 + i * 0.14, 0.06, 0.06, 16, C.Silver, Enum.Material.Metal)
    end

    local cAxis = makePart(model, "CrystalAxis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Purple, Enum.Material.Neon, 0, 1)
    local cWeld = weld(core, cAxis)
    for i = 1, 6 do
        local ang = math.rad((i - 1) * 60)
        local cr = makeWedge(model, "Crystal_" .. i, Vector3.new(0.14, 0.32, 0.14), (i % 2 == 0) and C.Purple or C.Cyan, Enum.Material.Neon)
        weld(cAxis, cr, CFrame.Angles(0, ang, 0) * CFrame.new(1.35, 0, 0))
    end

    addLight(core, C.Cyan, 12, 2.2)
    addParticles(core, C.Cyan, C.Purple, 18, 0.14, 1, 2.5, 0.4, 0.8)
    burstParticles(core, C.Cyan, 25)

    local t = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not hand.Parent then return end
        t += dt
        rootWeld.C0 = CFrame.new(0, 1.15 + math.sin(t * 3) * 0.1, 0)
        rAxes[1].C0 = CFrame.Angles(t * 2, t * 1.5, 0)
        rAxes[2].C0 = CFrame.Angles(-t * 1.6, 0, t * 2.2)
        rAxes[3].C0 = CFrame.Angles(0, -t * 2.4, t * 1.8)
        cWeld.C0 = CFrame.Angles(0, t * 2.5, 0)
    end)

    return {
        model = model, conn = conn,
        specialFn = function()
            TweenService:Create(shell, TweenInfo.new(0.25, Enum.EasingStyle.Quad, Enum.EasingDirection.Out, 0, true), { Size = Vector3.new(2.0, 2.0, 2.0) }):Play()
            burstParticles(core, C.Purple, 30)
        end,
        despawnFn = function() burstParticles(core, C.Cyan, 35); model:Destroy() end
    }
end

-- ========================================================================= --
-- 7. GOLDEN NAGA – DIVINE SERPENT (10 studs, 24 segments, spiral orbit)
-- ========================================================================= --
local function Build_GoldenNaga(char)
    local root = getLimb(char, "Root")
    if not root then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "GoldenNaga"

    local segs = {}
    local SEG_COUNT = 24
    for i = 1, SEG_COUNT do
        local frac = (i - 1) / (SEG_COUNT - 1)
        local sz = (i == 1) and Vector3.new(0.7, 0.55, 1.2) or Vector3.new(0.55 - frac * 0.4, 0.55 - frac * 0.4, 0.52)
        local p = makePart(model, i == 1 and "NagaHead" or ("NagaSeg_" .. i), Enum.PartType.Ball, sz, (i % 2 == 0) and C.AntiqueGold or C.Gold, Enum.Material.Metal, 0.4)
        local w = weld(root, p)
        if i == 1 then
            local gem = makePart(model, "ForeheadEmerald", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), C.Emerald, Enum.Material.Neon)
            weld(p, gem, CFrame.new(0, 0.24, -0.35))
            for _, s in ipairs({-1, 1}) do
                local eye = makePart(model, "NagaEye_" .. s, Enum.PartType.Ball, Vector3.new(0.12, 0.12, 0.12), C.Ruby, Enum.Material.Neon)
                weld(p, eye, CFrame.new(s * 0.26, 0.08, -0.45))
                local horn = makeWedge(model, "NagaHorn_" .. s, Vector3.new(0.09, 0.5, 0.12), C.Bronze, Enum.Material.Metal, 0.4)
                weld(p, horn, CFrame.new(s * 0.22, 0.35, 0.2) * CFrame.Angles(math.rad(-35), 0, math.rad(s * -15)))
            end
            addLight(p, C.Gold, 12, 2.0)
            addParticles(p, C.Gold, C.Emerald, 16, 0.16, 1, 2, 0.4, 0.8)
        end
        table.insert(segs, { part = p, weld = w })
    end

    burstParticles(segs[1].part, C.Gold, 30)

    local t, speedMult = 0, 1
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not root.Parent then return end
        t += dt * speedMult
        for i, s in ipairs(segs) do
            local phase = t * 2.2 - (i - 1) * 0.24
            local rad = 3.2
            local x = math.cos(phase) * rad
            local z = math.sin(phase) * rad
            local y = -0.8 + math.sin(phase * 1.5) * 1.6
            local nextP = phase + 0.1
            local nx, nz = math.cos(nextP) * rad, math.sin(nextP) * rad
            local ny = -0.8 + math.sin(nextP * 1.5) * 1.6
            s.weld.C0 = CFrame.lookAt(Vector3.new(x, y, z), Vector3.new(nx, ny, nz))
        end
    end)

    return {
        model = model, conn = conn,
        specialFn = function() speedMult = 2.8; burstParticles(segs[1].part, C.Gold, 35); task.delay(1.8, function() speedMult = 1 end) end,
        despawnFn = function() burstParticles(segs[1].part, C.Gold, 35); model:Destroy() end
    }
end

-- ========================================================================= --
-- 8. DIVINE HALO – CELESTIAL HEAD RING (2.8 inner, 3.2 outer, 12 sym, 8 gems)
-- ========================================================================= --
local function Build_DivineHalo(char)
    local head = getLimb(char, "Head")
    if not head then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "DivineHalo"

    local pivot = makePart(model, "HaloPivot", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Gold, Enum.Material.Metal, 0, 1)
    weld(head, pivot, CFrame.new(0, 0.3, 0.75))

    local inAxis = makePart(model, "InnerHaloAxis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Gold, Enum.Material.Metal, 0, 1)
    local inWeld = weld(pivot, inAxis)
    local outAxis = makePart(model, "OuterHaloAxis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Gold, Enum.Material.Metal, 0, 1)
    local outWeld = weld(pivot, outAxis)

    makeHollowRing(model, inAxis, "InnerHalo", 1.4, 0.12, 0.12, 24, C.BrightGold, Enum.Material.Neon)
    makeHollowRing(model, outAxis, "OuterHalo", 1.6, 0.10, 0.10, 28, C.Gold, Enum.Material.Metal)

    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local sym = makeWedge(model, "Symbol_" .. i, Vector3.new(0.08, 0.32, 0.12), C.White, Enum.Material.Neon)
        weld(outAxis, sym, CFrame.Angles(0, 0, ang) * CFrame.new(0, 1.82, 0))
    end
    local gems = {}
    for i = 1, 8 do
        local ang = math.rad((i - 1) * 45)
        local g = makePart(model, "HaloGem_" .. i, Enum.PartType.Ball, Vector3.new(0.18, 0.18, 0.18), (i % 2 == 0) and C.Cyan or C.Purple, Enum.Material.Neon)
        weld(inAxis, g, CFrame.Angles(0, 0, ang) * CFrame.new(0, 1.15, 0))
        table.insert(gems, g)
    end

    addLight(pivot, C.White, 12, 2.0)
    addParticles(pivot, C.BrightGold, C.Cyan, 15, 0.15, 0.6, 1.5, 0.5, 1.0)
    burstParticles(pivot, C.White, 25)

    local t = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not head.Parent then return end
        t += dt
        inWeld.C0 = CFrame.Angles(0, 0, math.rad((t * 45) % 360))
        outWeld.C0 = CFrame.Angles(0, 0, math.rad((-t * 35) % 360))
        local idx = (math.floor(t * 5) % #gems) + 1
        for i, g in ipairs(gems) do g.Transparency = (i == idx) and 0 or 0.4 end
    end)

    return {
        model = model, conn = conn,
        specialFn = function() burstParticles(pivot, C.Cyan, 35) end,
        despawnFn = function() burstParticles(pivot, C.BrightGold, 30); model:Destroy() end
    }
end

-- ========================================================================= --
-- 9. LEGENDARY KATANA – CELESTIAL SWORD (4.5L, 3.2 blade, 1.1 handle, Trail)
-- ========================================================================= --
local function Build_LegendaryKatana(char)
    local hand = getLimb(char, "RightHand")
    if not hand then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "LegendaryKatana"

    local handle = makePart(model, "Handle", Enum.PartType.Block, Vector3.new(0.14, 1.1, 0.18), C.BlackMetal, Enum.Material.Fabric, 0)
    local rootWeld = weld(hand, handle, CFrame.new(0, -0.2, -0.3) * CFrame.Angles(math.rad(-90), 0, 0))

    local pommel = makePart(model, "Pommel", Enum.PartType.Ball, Vector3.new(0.22, 0.22, 0.22), C.Gold, Enum.Material.Metal, 0.45)
    weld(handle, pommel, CFrame.new(0, -0.6, 0))

    local guard = makePart(model, "Guard", Enum.PartType.Cylinder, Vector3.new(0.12, 0.75, 0.75), C.Gold, Enum.Material.Metal, 0.45)
    weld(handle, guard, CFrame.new(0, 0.58, 0) * CFrame.Angles(0, 0, math.rad(90)))
    local gem = makePart(model, "GuardSapphire", Enum.PartType.Ball, Vector3.new(0.18, 0.18, 0.18), C.Sapphire, Enum.Material.Neon)
    weld(guard, gem, CFrame.new(0, 0, 0))

    local blade = makePart(model, "Blade", Enum.PartType.Block, Vector3.new(0.06, 3.2, 0.22), C.Silver, Enum.Material.Metal, 0.5)
    weld(handle, blade, CFrame.new(0, 2.2, 0))
    local edge = makePart(model, "BladeEdge", Enum.PartType.Block, Vector3.new(0.04, 3.2, 0.08), C.Cyan, Enum.Material.Neon)
    weld(blade, edge, CFrame.new(0, 0, -0.14))

    local att0 = Instance.new("Attachment", blade); att0.Position = Vector3.new(0, -1.5, -0.14)
    local att1 = Instance.new("Attachment", blade); att1.Position = Vector3.new(0, 1.6, -0.14)
    local trail = Instance.new("Trail", blade)
    trail.Attachment0 = att0; trail.Attachment1 = att1
    trail.Color = ColorSequence.new(C.Cyan, C.Sapphire)
    trail.Lifetime = 0.35; trail.LightEmission = 1

    addLight(edge, C.Cyan, 10, 1.8)
    addParticles(blade, C.Cyan, C.White, 14, 0.12, 0.8, 2, 0.3, 0.6)
    burstParticles(guard, C.Cyan, 25)

    local t, swing = 0, 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not hand.Parent then return end
        t += dt
        if swing > 0 then swing = math.max(0, swing - dt) end
        local slashAng = swing > 0 and math.sin(swing * math.pi * 2) * 85 or math.sin(t * 2) * 5
        rootWeld.C0 = CFrame.new(0, -0.2, -0.3) * CFrame.Angles(math.rad(-90 + slashAng), 0, 0)
    end)

    return {
        model = model, conn = conn,
        specialFn = function() swing = 0.6; burstParticles(edge, C.Cyan, 30) end,
        despawnFn = function() burstParticles(blade, C.Cyan, 30); model:Destroy() end
    }
end

-- ========================================================================= --
-- 10. DIVINE LOTUS – MAGICAL FLOATING FLOWER (Dia: 3, 3 petal layers)
-- ========================================================================= --
local function Build_DivineLotus(char)
    local root = getLimb(char, "Root")
    if not root then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "DivineLotus"

    local base = makePart(model, "LotusBase", Enum.PartType.Cylinder, Vector3.new(0.18, 1.4, 1.4), C.Gold, Enum.Material.Metal, 0.4)
    local rootWeld = weld(root, base, CFrame.new(-2.4, 0.8, 0.5) * CFrame.Angles(0, 0, math.rad(90)))

    local orb = makePart(model, "CenterOrb", Enum.PartType.Ball, Vector3.new(0.65, 0.65, 0.65), C.YellowGlow, Enum.Material.Neon)
    weld(base, orb, CFrame.new(0.45, 0, 0))

    local layers = {
        { count = 12, rad = 1.15, tilt = 62, col = C.PinkGold, sz = Vector3.new(0.12, 0.95, 0.45) },
        { count = 10, rad = 0.82, tilt = 42, col = C.RosePink, sz = Vector3.new(0.11, 0.8, 0.38) },
        { count = 8,  rad = 0.52, tilt = 22, col = C.White,    sz = Vector3.new(0.10, 0.62, 0.30) }
    }
    for li, ly in ipairs(layers) do
        for i = 1, ly.count do
            local ang = math.rad((i - 1) * (360 / ly.count))
            local pet = makeWedge(model, "Petal_L" .. li .. "_" .. i, ly.sz, ly.col, Enum.Material.SmoothPlastic, 0.2)
            weld(base, pet, CFrame.Angles(ang, 0, 0) * CFrame.new(0.3, 0, ly.rad) * CFrame.Angles(math.rad(ly.tilt), 0, math.rad(-90)))
        end
    end

    addLight(orb, C.YellowGlow, 12, 2.0)
    addParticles(orb, C.YellowGlow, C.Cyan, 16, 0.14, 0.6, 1.8, 0.6, 1.2)
    burstParticles(orb, C.RosePink, 25)

    local t = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not root.Parent then return end
        t += dt
        rootWeld.C0 = CFrame.new(-2.4, 0.8 + math.sin(t * 2) * 0.2, 0.5) * CFrame.Angles(0, math.rad((t * 30) % 360), math.rad(90))
    end)

    return {
        model = model, conn = conn,
        specialFn = function() burstParticles(orb, C.YellowGlow, 35) end,
        despawnFn = function() burstParticles(orb, C.PinkGold, 30); model:Destroy() end
    }
end

-- ========================================================================= --
-- 11. GALAXY PORTAL – COSMIC DIMENSION GATE (7H x 5.5W, 3 rings, 12 symbols)
-- ========================================================================= --
local function Build_GalaxyPortal(char)
    local root = getLimb(char, "Root")
    if not root then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "GalaxyPortal"

    local pivot = makePart(model, "PortalPivot", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), C.Purple, Enum.Material.Neon, 0, 1)
    weld(root, pivot, CFrame.new(0, 1.5, 3.2))

    local surface = makePart(model, "PortalSurface", Enum.PartType.Cylinder, Vector3.new(0.08, 5.2, 5.2), C.Sapphire, Enum.Material.Neon, 0, 0.35)
    weld(pivot, surface, CFrame.Angles(0, math.rad(90), 0))

    local r1 = makePart(model, "Ring1Axis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.DarkSteel, Enum.Material.Metal, 0, 1); local w1 = weld(pivot, r1)
    local r2 = makePart(model, "Ring2Axis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Purple, Enum.Material.Metal, 0, 1); local w2 = weld(pivot, r2)
    local r3 = makePart(model, "Ring3Axis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Cyan, Enum.Material.Neon, 0, 1); local w3 = weld(pivot, r3)

    makeHollowRing(model, r1, "Ring1", 2.75, 0.30, 0.25, 28, C.DarkSteel, Enum.Material.Metal)
    makeHollowRing(model, r2, "Ring2", 2.35, 0.18, 0.18, 24, C.Purple, Enum.Material.Neon)
    makeHollowRing(model, r3, "Ring3", 1.90, 0.12, 0.12, 20, C.Cyan, Enum.Material.Neon)

    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local sym = makePart(model, "CosmicSymbol_" .. i, Enum.PartType.Block, Vector3.new(0.28, 0.28, 0.28), C.Purple, Enum.Material.Neon)
        weld(r1, sym, CFrame.Angles(0, 0, ang) * CFrame.new(0, 3.15, 0) * CFrame.Angles(0, 0, math.rad(45)))
    end

    addLight(pivot, C.Purple, 16, 2.5)
    addParticles(surface, C.Cyan, C.Purple, 26, 0.22, 1, 3, 0.6, 1.2)
    burstParticles(pivot, C.Purple, 40)

    local t = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not root.Parent then return end
        t += dt
        w1.C0 = CFrame.Angles(0, 0, math.rad((t * 25) % 360))
        w2.C0 = CFrame.Angles(0, 0, math.rad((-t * 45) % 360))
        w3.C0 = CFrame.Angles(0, 0, math.rad((t * 70) % 360))
    end)

    return {
        model = model, conn = conn,
        specialFn = function() burstParticles(surface, C.Cyan, 45) end,
        despawnFn = function() burstParticles(pivot, C.Purple, 45); model:Destroy() end
    }
end

-- ========================================================================= --
-- 12. PHOENIX COMPANION – FIREBIRD PET (4.5 wingspan, 1.8H, 6 tail feathers)
-- ========================================================================= --
local function Build_PhoenixCompanion(char)
    local root = getLimb(char, "Root")
    if not root then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "PhoenixCompanion"

    local body = makePart(model, "PhoenixBody", Enum.PartType.Ball, Vector3.new(0.8, 0.9, 1.4), C.DeepRed, Enum.Material.Metal, 0.3)
    local rootWeld = weld(root, body, CFrame.new(-2.8, 2.4, 0))

    local head = makePart(model, "Head", Enum.PartType.Ball, Vector3.new(0.55, 0.55, 0.6), C.Orange, Enum.Material.Metal, 0.3)
    weld(body, head, CFrame.new(0, 0.45, -0.75))
    local beak = makeWedge(model, "Beak", Vector3.new(0.14, 0.35, 0.16), C.Gold, Enum.Material.Metal, 0.45)
    weld(head, beak, CFrame.new(0, -0.05, -0.4) * CFrame.Angles(math.rad(-90), 0, 0))

    local lw = makeWedge(model, "LeftWing", Vector3.new(0.1, 2.1, 1.0), C.Orange, Enum.Material.Neon)
    local lwW = weld(body, lw, CFrame.new(-0.45, 0.1, 0) * CFrame.Angles(0, 0, math.rad(85)))
    local rw = makeWedge(model, "RightWing", Vector3.new(0.1, 2.1, 1.0), C.Orange, Enum.Material.Neon)
    local rwW = weld(body, rw, CFrame.new(0.45, 0.1, 0) * CFrame.Angles(0, 0, math.rad(-85)))

    for i = 1, 6 do
        local off = -0.35 + (i - 1) * 0.14
        local tf = makeWedge(model, "TailFeather_" .. i, Vector3.new(0.08, 1.6, 0.22), (i % 2 == 0) and C.YellowGlow or C.Orange, Enum.Material.Neon)
        weld(body, tf, CFrame.new(off, -0.1, 1.2) * CFrame.Angles(math.rad(80), 0, 0))
    end

    addLight(body, C.Orange, 14, 2.2)
    addParticles(body, C.YellowGlow, C.Orange, 20, 0.2, 1, 3, 0.4, 0.8)
    burstParticles(body, C.Orange, 30)

    local t, loopBoost = 0, 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not root.Parent then return end
        t += dt
        if loopBoost > 0 then loopBoost = math.max(0, loopBoost - dt) end
        local ang = t * (loopBoost > 0 and 4.5 or 1.4)
        local rad = 3.6
        rootWeld.C0 = CFrame.new(math.cos(ang) * rad, 2.6 + math.sin(t * 3) * 0.4, math.sin(ang) * rad) * CFrame.Angles(0, -ang, 0)
        local fl = math.sin(t * 10) * 32
        lwW.C0 = CFrame.new(-0.45, 0.1, 0) * CFrame.Angles(0, 0, math.rad(82 + fl))
        rwW.C0 = CFrame.new(0.45, 0.1, 0) * CFrame.Angles(0, 0, math.rad(-82 - fl))
    end)

    return {
        model = model, conn = conn,
        specialFn = function() loopBoost = 2.0; burstParticles(body, C.YellowGlow, 40) end,
        despawnFn = function() burstParticles(body, C.Orange, 45); model:Destroy() end
    }
end

-- ========================================================================= --
-- 13. CRYSTAL SHARDS – FLOATING MAGIC CRYSTALS (14 orbiting crystals)
-- ========================================================================= --
local function Build_CrystalShards(char)
    local root = getLimb(char, "Root")
    if not root then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "CrystalShards"

    local orbitRoot = makePart(model, "OrbitRoot", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Purple, Enum.Material.Neon, 0, 1)
    weld(root, orbitRoot)

    local crystals = {}
    local cols = { C.Purple, C.Cyan, C.RosePink }
    for i = 1, 14 do
        local col = cols[(i % 3) + 1]
        local sz = 0.45 + (i % 4) * 0.16
        local cr = makeWedge(model, string.format("Crystal%02d", i), Vector3.new(sz * 0.55, sz, sz * 0.55), col, Enum.Material.Neon, 0, 0.15)
        local w = weld(orbitRoot, cr)
        table.insert(crystals, { part = cr, weld = w, baseRad = 2.4 + (i % 3) * 0.45, yOff = -0.5 + (i % 5) * 0.55, phase = (i / 14) * math.pi * 2 })
    end

    addLight(orbitRoot, C.Purple, 12, 1.8)
    addParticles(orbitRoot, C.Purple, C.Cyan, 16, 0.15, 1, 2, 0.5, 1.0)
    burstParticles(orbitRoot, C.Purple, 30)

    local t, pulse = 0, 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not root.Parent then return end
        t += dt
        if pulse > 0 then pulse = math.max(0, pulse - dt) end
        local extraRad = pulse > 0 and math.sin(pulse * math.pi) * 1.8 or 0
        for _, c in ipairs(crystals) do
            local ang = c.phase + t * 1.3
            local r = c.baseRad + extraRad
            c.weld.C0 = CFrame.new(math.cos(ang) * r, c.yOff + math.sin(t * 2.5 + c.phase) * 0.25, math.sin(ang) * r) * CFrame.Angles(t * 2, t * 1.5, 0)
        end
    end)

    return {
        model = model, conn = conn,
        specialFn = function() pulse = 1.0; burstParticles(orbitRoot, C.Cyan, 35) end,
        despawnFn = function() burstParticles(orbitRoot, C.Purple, 35); model:Destroy() end
    }
end

-- ========================================================================= --
-- 14. MECHANICAL WINGS – LEGENDARY TECHNO WINGS (4H x 2.8W, 3 layers)
-- ========================================================================= --
local function Build_MechanicalWings(char)
    local torso = getLimb(char, "Back")
    if not torso then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "MechanicalWings"

    local motorCore = makePart(model, "MotorParts", Enum.PartType.Cylinder, Vector3.new(0.45, 0.95, 0.95), C.DarkSteel, Enum.Material.Metal, 0.4)
    weld(torso, motorCore, CFrame.new(0, 0.2, 0.65) * CFrame.Angles(0, math.rad(90), 0))
    local coreGlow = makePart(model, "EnergyCore", Enum.PartType.Cylinder, Vector3.new(0.5, 0.5, 0.5), C.Cyan, Enum.Material.Neon)
    weld(motorCore, coreGlow)

    local lHinge = makePart(model, "LeftHinge", Enum.PartType.Ball, Vector3.new(0.25, 0.25, 0.25), C.Silver, Enum.Material.Metal, 0.4)
    local lWeld = weld(motorCore, lHinge, CFrame.new(0, 0.1, -0.45))
    local rHinge = makePart(model, "RightHinge", Enum.PartType.Ball, Vector3.new(0.25, 0.25, 0.25), C.Silver, Enum.Material.Metal, 0.4)
    local rWeld = weld(motorCore, rHinge, CFrame.new(0, 0.1, 0.45))

    local function buildTechWing(name, hinge, sign)
        local f = Instance.new("Folder", model); f.Name = name
        local frameBar = makePart(f, "FrameBar", Enum.PartType.Block, Vector3.new(2.2, 0.18, 0.18), C.Gold, Enum.Material.Metal, 0.45)
        weld(hinge, frameBar, CFrame.new(sign * 1.1, 0.6, 0) * CFrame.Angles(0, 0, math.rad(sign * 22)))
        for i = 1, 10 do
            local frac = (i - 1) / 9
            local blade = makeWedge(f, "MetalBlade_" .. i, Vector3.new(0.08, 2.2 - frac * 0.8, 0.26), (i % 2 == 0) and C.Silver or C.Gold, Enum.Material.Metal, 0.45)
            weld(hinge, blade, CFrame.new(sign * (0.4 + frac * 1.8), 0.7 - frac * 1.1, 0.15) * CFrame.Angles(0, 0, math.rad(sign * (-35 + frac * 70))))
            local line = makePart(f, "EnergyLine_" .. i, Enum.PartType.Block, Vector3.new(0.05, 1.5 - frac * 0.5, 0.06), C.Cyan, Enum.Material.Neon)
            weld(blade, line, CFrame.new(0, 0, -0.14))
        end
    end

    buildTechWing("LeftWingFrame", lHinge, -1)
    buildTechWing("RightWingFrame", rHinge, 1)
    addLight(coreGlow, C.Cyan, 12, 2.2)
    addParticles(coreGlow, C.Cyan, C.White, 14, 0.14, 1, 2.5, 0.3, 0.7)
    burstParticles(motorCore, C.Cyan, 30)

    local t, expand = 0, 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not torso.Parent then return end
        t += dt
        if expand > 0 then expand = math.max(0, expand - dt) end
        local sweep = (expand > 0 and 35 or 12) * math.sin(t * (expand > 0 and 6 or 2.5))
        lWeld.C0 = CFrame.new(0, 0.1, -0.45) * CFrame.Angles(0, math.rad(15 + sweep), 0)
        rWeld.C0 = CFrame.new(0, 0.1, 0.45) * CFrame.Angles(0, math.rad(-15 - sweep), 0)
    end)

    return {
        model = model, conn = conn,
        specialFn = function() expand = 1.8; burstParticles(coreGlow, C.Cyan, 35) end,
        despawnFn = function() burstParticles(motorCore, C.Gold, 30); model:Destroy() end
    }
end

-- ========================================================================= --
-- 15. THUNDER AURA – DIVINE LIGHTNING EFFECT (3 Rings + Nodes + Beams)
-- ========================================================================= --
local function Build_ThunderAura(char)
    local root = getLimb(char, "Root")
    if not root then return end
    local folder = getCharacterFolder(char)
    local model = Instance.new("Model", folder)
    model.Name = "ThunderAura"

    local footAxis = makePart(model, "FootRingAxis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Cyan, Enum.Material.Neon, 0, 1)
    local fw = weld(root, footAxis, CFrame.new(0, -2.5, 0) * CFrame.Angles(math.rad(90), 0, 0))
    makeHollowRing(model, footAxis, "FootRing", 2.4, 0.10, 0.10, 24, C.ElectricBlue, Enum.Material.Neon, 0.25)

    local waistAxis = makePart(model, "WaistRingAxis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Cyan, Enum.Material.Neon, 0, 1)
    local ww = weld(root, waistAxis, CFrame.new(0, -0.2, 0) * CFrame.Angles(math.rad(90), 0, 0))
    makeHollowRing(model, waistAxis, "WaistRing", 1.85, 0.08, 0.08, 20, C.Cyan, Enum.Material.Neon, 0.3)

    local backAxis = makePart(model, "BackRingAxis", Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), C.Purple, Enum.Material.Neon, 0, 1)
    local bw = weld(root, backAxis, CFrame.new(0, 0.8, 1.1))
    makeHollowRing(model, backAxis, "BackRing", 1.9, 0.09, 0.09, 20, C.White, Enum.Material.Neon, 0.2)

    local beams = {}
    local nodes = {}
    for i = 1, 6 do
        local ang = math.rad((i - 1) * 60)
        local n = makePart(model, "ElectricNode_" .. i, Enum.PartType.Ball, Vector3.new(0.18, 0.18, 0.18), C.White, Enum.Material.Neon)
        weld(root, n, CFrame.new(math.cos(ang) * 2.1, -1.5 + (i % 3) * 1.4, math.sin(ang) * 2.1))
        local att = Instance.new("Attachment", n)
        table.insert(nodes, att)
    end
    for i = 1, #nodes do
        local nextAtt = nodes[(i % #nodes) + 1]
        local b = Instance.new("Beam", model)
        b.Name = "LightningBeam_" .. i
        b.Attachment0 = nodes[i]; b.Attachment1 = nextAtt
        b.Color = ColorSequence.new(C.ElectricBlue, C.White)
        b.Width0 = 0.12; b.Width1 = 0.12; b.LightEmission = 1
        b.CurveSize0 = 0.8; b.CurveSize1 = -0.8
        table.insert(beams, b)
    end

    local light = addLight(root, C.ElectricBlue, 15, 2.4)
    addParticles(root, C.ElectricBlue, C.White, 22, 0.16, 2, 4, 0.3, 0.6)
    burstParticles(root, C.ElectricBlue, 35)

    local t = 0
    local conn = RunService.RenderStepped:Connect(function(dt)
        if not model.Parent or not root.Parent then return end
        t += dt
        fw.C0 = CFrame.new(0, -2.5, 0) * CFrame.Angles(math.rad(90), 0, math.rad((t * 60) % 360))
        ww.C0 = CFrame.new(0, -0.2, 0) * CFrame.Angles(math.rad(90), 0, math.rad((-t * 80) % 360))
        bw.C0 = CFrame.new(0, 0.8, 1.1) * CFrame.Angles(0, 0, math.rad((t * 50) % 360))
        for _, b in ipairs(beams) do
            b.Enabled = math.random() > 0.35
        end
        light.Brightness = 2.0 + math.random() * 1.2
    end)

    return {
        model = model, conn = conn,
        specialFn = function() burstParticles(root, C.White, 45) end,
        despawnFn = function() burstParticles(root, C.ElectricBlue, 35); model:Destroy() end
    }
end

-- ========================================================================= --
-- [MASTER REGISTRY & OBSIDIAN GLASS COLLECTION UI]
-- ========================================================================= --
local OBJECT_LIST = {
    { Name = "1. DivineTrishul",    Fn = Build_DivineTrishul },
    { Name = "2. PhoenixWings",     Fn = Build_PhoenixWings },
    { Name = "3. RoyalCrown",       Fn = Build_RoyalCrown },
    { Name = "4. MiniDragon",       Fn = Build_MiniDragon },
    { Name = "5. DivineArmor",      Fn = Build_DivineArmor },
    { Name = "6. EnergyOrb",        Fn = Build_EnergyOrb },
    { Name = "7. GoldenNaga",       Fn = Build_GoldenNaga },
    { Name = "8. DivineHalo",       Fn = Build_DivineHalo },
    { Name = "9. LegendaryKatana",  Fn = Build_LegendaryKatana },
    { Name = "10. DivineLotus",     Fn = Build_DivineLotus },
    { Name = "11. GalaxyPortal",    Fn = Build_GalaxyPortal },
    { Name = "12. PhoenixCompanion",Fn = Build_PhoenixCompanion },
    { Name = "13. CrystalShards",   Fn = Build_CrystalShards },
    { Name = "14. MechanicalWings", Fn = Build_MechanicalWings },
    { Name = "15. ThunderAura",     Fn = Build_ThunderAura }
}

local function toggleObject(entry)
    local char = LocalPlayer.Character
    if not char then return false end
    if ActiveObjects[entry.Name] then
        local obj = ActiveObjects[entry.Name]
        if obj.conn then obj.conn:Disconnect() end
        if obj.despawnFn then obj.despawnFn() end
        ActiveObjects[entry.Name] = nil
        return false
    else
        local built = entry.Fn(char)
        if built then
            ActiveObjects[entry.Name] = built
            return true
        end
    end
    return false
end

-- Compact Obsidian UI
local sg = Instance.new("ScreenGui", UI_PARENT)
sg.Name = "ZaynLegendaryCollectionUI"
sg.ResetOnSpawn = false

local panel = Instance.new("Frame", sg)
panel.Size = UDim2.new(0, 260, 0, 380)
panel.Position = UDim2.new(0.02, 0, 0.22, 0)
panel.BackgroundColor3 = Color3.fromRGB(12, 12, 18)
panel.BackgroundTransparency = 0.08
Instance.new("UICorner", panel).CornerRadius = UDim.new(0, 14)
local stroke = Instance.new("UIStroke", panel); stroke.Color = C.Gold; stroke.Thickness = 1.5

local header = Instance.new("TextLabel", panel)
header.Size = UDim2.new(1, -35, 0, 36)
header.Position = UDim2.new(0, 12, 0, 0)
header.BackgroundTransparency = 1
header.Text = "👑 ZAYN 15 LEGENDARY 3D"
header.Font = Enum.Font.GothamBlack
header.TextSize = 11
header.TextColor3 = C.Gold
header.TextXAlignment = Enum.TextXAlignment.Left

local closeBtn = Instance.new("TextButton", panel)
closeBtn.Size = UDim2.new(0, 26, 0, 26)
closeBtn.Position = UDim2.new(1, -30, 0, 5)
closeBtn.BackgroundTransparency = 1
closeBtn.Text = "✕"
closeBtn.Font = Enum.Font.GothamBold
closeBtn.TextSize = 13
closeBtn.TextColor3 = Color3.fromRGB(200, 200, 215)
closeBtn.MouseButton1Click:Connect(function()
    for _, obj in pairs(ActiveObjects) do
        if obj.conn then obj.conn:Disconnect() end
        if obj.despawnFn then obj.despawnFn() end
    end
    ActiveObjects = {}
    sg:Destroy()
end)

-- Draggable Header
local dragging, dragStart, startPos = false, nil, nil
header.InputBegan:Connect(function(ip)
    if ip.UserInputType == Enum.UserInputType.MouseButton1 or ip.UserInputType == Enum.UserInputType.Touch then
        dragging = true; dragStart = ip.Position; startPos = panel.Position
    end
end)
UserInputService.InputChanged:Connect(function(ip)
    if dragging and (ip.UserInputType == Enum.UserInputType.MouseMovement or ip.UserInputType == Enum.UserInputType.Touch) then
        local d = ip.Position - dragStart
        panel.Position = UDim2.new(startPos.X.Scale, startPos.X.Offset + d.X, startPos.Y.Scale, startPos.Y.Offset + d.Y)
    end
end)
UserInputService.InputEnded:Connect(function(ip)
    if ip.UserInputType == Enum.UserInputType.MouseButton1 or ip.UserInputType == Enum.UserInputType.Touch then
        dragging = false
    end
end)

local scroll = Instance.new("ScrollingFrame", panel)
scroll.Size = UDim2.new(1, -16, 1, -44)
scroll.Position = UDim2.new(0, 8, 0, 38)
scroll.BackgroundTransparency = 1
scroll.ScrollBarThickness = 4
scroll.CanvasSize = UDim2.new(0, 0, 0, #OBJECT_LIST * 36)

local layout = Instance.new("UIListLayout", scroll)
layout.Padding = UDim.new(0, 5)

for _, entry in ipairs(OBJECT_LIST) do
    local row = Instance.new("Frame", scroll)
    row.Size = UDim2.new(1, -6, 0, 30)
    row.BackgroundColor3 = Color3.fromRGB(22, 22, 32)
    Instance.new("UICorner", row).CornerRadius = UDim.new(0, 8)

    local equipBtn = Instance.new("TextButton", row)
    equipBtn.Size = UDim2.new(0.76, 0, 1, 0)
    equipBtn.BackgroundTransparency = 1
    equipBtn.Text = "  " .. entry.Name
    equipBtn.Font = Enum.Font.GothamBold
    equipBtn.TextSize = 10
    equipBtn.TextColor3 = Color3.fromRGB(235, 235, 245)
    equipBtn.TextXAlignment = Enum.TextXAlignment.Left

    local specBtn = Instance.new("TextButton", row)
    specBtn.Size = UDim2.new(0.22, 0, 0.78, 0)
    specBtn.Position = UDim2.new(0.76, 0, 0.11, 0)
    specBtn.BackgroundColor3 = Color3.fromRGB(45, 45, 65)
    specBtn.Text = "⚡FX"
    specBtn.Font = Enum.Font.GothamBlack
    specBtn.TextSize = 9
    specBtn.TextColor3 = C.Cyan
    Instance.new("UICorner", specBtn).CornerRadius = UDim.new(0, 6)

    local function updateRowVisual(isOn)
        row.BackgroundColor3 = isOn and Color3.fromRGB(25, 65, 55) or Color3.fromRGB(22, 22, 32)
        equipBtn.TextColor3 = isOn and C.Gold or Color3.fromRGB(235, 235, 245)
    end

    equipBtn.MouseButton1Click:Connect(function()
        local isOn = toggleObject(entry)
        updateRowVisual(isOn)
    end)

    specBtn.MouseButton1Click:Connect(function()
        if not ActiveObjects[entry.Name] then
            local isOn = toggleObject(entry)
            updateRowVisual(isOn)
        end
        local obj = ActiveObjects[entry.Name]
        if obj and obj.specialFn then
            obj.specialFn()
        end
    end)
end
