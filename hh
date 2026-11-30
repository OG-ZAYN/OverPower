-- ========================================================================= --
-- 🐉 PROJECT: ZAYN – ETERNAL DRAGON SPIRIT (EASTERN CELESTIAL 3D EDITION)   --
-- Scale: ~15 Studs (2.5-3x Character Height) | 26 Articulated 3D Segments   --
-- Rigging: Motor6D Spine + Hinged Jaw + 4 Clawed Legs + 3 Tail Energy Fins  --
-- Animations: Summon | Idle | Roar | Circle | Flight | Dismiss              --
-- ========================================================================= --

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local TweenService = game:GetService("TweenService")
local UserInputService = game:GetService("UserInputService")
local CoreGui = game:GetService("CoreGui")

local LocalPlayer = Players.LocalPlayer
local UI_PARENT = (gethui and gethui()) or CoreGui

-- Cleanup Old Test UI
local oldGui = UI_PARENT:FindFirstChild("ZaynEternalDragonUI")
if oldGui then oldGui:Destroy() end

-- ========================================================================= --
-- [MODULE 1] : DragonConfig (Exact Hex Palette & Proportions)
-- ========================================================================= --
local DragonConfig = {
    Colors = {
        MidnightBlack   = Color3.fromRGB(9, 11, 32),    -- #090B20
        DeepRoyalPurple = Color3.fromRGB(53, 20, 95),   -- #35145F (Dominant)
        MysticViolet    = Color3.fromRGB(116, 53, 201), -- #7435C9 (Secondary)
        ElectricCyan    = Color3.fromRGB(56, 232, 255), -- #38E8FF (Magical Highlight)
        IceBlue         = Color3.fromRGB(166, 245, 255),-- #A6F5FF
        SoftLavender    = Color3.fromRGB(183, 139, 255) -- #B78BFF
    },
    Body = {
        SegmentCount   = 26,
        SegmentSpacing = 0.58, -- Total body length ~15 studs
        MaxRadius      = 0.72,
        MinRadius      = 0.14
    },
    Timings = {
        SummonDuration  = 2.6,
        RoarDuration    = 2.4,
        DismissDuration = 2.0
    }
}

-- ========================================================================= --
-- [MODULE 2] : DragonGeometry (3D Helpers, R6/R15 Root, Motor6D)
-- ========================================================================= --
local DragonGeometry = {}

function DragonGeometry.GetStableRoot(char)
    if not char then return nil end
    return char:FindFirstChild("HumanoidRootPart")
        or char:FindFirstChild("UpperTorso")
        or char:FindFirstChild("Torso")
end

function DragonGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
    local p = Instance.new("Part")
    p.Name = name
    p.Shape = shape or Enum.PartType.Block
    p.Size = size
    p.Color = color
    p.Material = mat or Enum.Material.Metal
    p.Reflectance = refl or 0.18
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

function DragonGeometry.MakeWedge(parent, name, size, color, mat, refl, trans)
    local w = Instance.new("WedgePart")
    w.Name = name
    w.Size = size
    w.Color = color
    w.Material = mat or Enum.Material.Metal
    w.Reflectance = refl or 0.2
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

function DragonGeometry.Weld(p0, p1, c0)
    p1.CFrame = p0.CFrame * (c0 or CFrame.new())
    local w = Instance.new("Weld")
    w.Part0 = p0
    w.Part1 = p1
    w.C0 = c0 or CFrame.new()
    w.Parent = p1
    return w
end

function DragonGeometry.CreateMotor(parent, name, p0, p1, c0, c1)
    p1.CFrame = p0.CFrame * (c0 or CFrame.new())
    local m = Instance.new("Motor6D")
    m.Name = name
    m.Part0 = p0
    m.Part1 = p1
    m.C0 = c0 or CFrame.new()
    m.C1 = c1 or CFrame.new()
    m.Parent = parent
    return m
end

-- ========================================================================= --
-- [MODULE 3] : DragonBuilder (Head, Serpentine Body, Legs, Tail Fins)
-- ========================================================================= --
local DragonBuilder = {}

-- Builds Detailed Eastern Dragon Head (Elongated Snout, Hinged Jaw, Horns, Whiskers, Mane)
function DragonBuilder.BuildHead(headFolder, headRoot, motorsFolder)
    local Col = DragonConfig.Colors
    local G = DragonGeometry

    -- Main Cranium
    local cranium = G.MakePart(headFolder, "Cranium", Enum.PartType.Block, Vector3.new(1.05, 0.78, 1.35), Col.DeepRoyalPurple, Enum.Material.Metal, 0.22)
    G.Weld(headRoot, cranium, CFrame.new(0, 0.1, 0))

    -- Elongated Upper Snout
    local snout = G.MakePart(headFolder, "UpperSnout", Enum.PartType.Block, Vector3.new(0.76, 0.48, 1.15), Col.DeepRoyalPurple, Enum.Material.Metal, 0.22)
    G.Weld(cranium, snout, CFrame.new(0, -0.08, -1.05))

    local noseBridge = G.MakeWedge(headFolder, "ForeheadRidge", Vector3.new(0.52, 0.32, 1.25), Col.MidnightBlack, Enum.Material.Metal, 0.28)
    G.Weld(cranium, noseBridge, CFrame.new(0, 0.42, -0.45))

    -- Forehead Scales & Crest
    for i = 1, 3 do
        local sc = G.MakeWedge(headFolder, "ForeheadScale_" .. i, Vector3.new(0.18, 0.22, 0.35), Col.MysticViolet, Enum.Material.Metal, 0.25)
        G.Weld(cranium, sc, CFrame.new(0, 0.52 - i * 0.04, 0.2 - i * 0.35) * CFrame.Angles(math.rad(-15), 0, 0))
    end

    -- Hinged Lower Jaw (Opens during Dragon Roar)
    local jawPivot = G.MakePart(headFolder, "JawPivot", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.MidnightBlack, Enum.Material.Metal, 0, 1)
    local jawBaseC0 = CFrame.new(0, -0.26, -0.25)
    local jawMotor = G.CreateMotor(motorsFolder, "JawMotor", cranium, jawPivot, jawBaseC0, CFrame.new())

    local lowerJaw = G.MakePart(headFolder, "LowerJaw", Enum.PartType.Block, Vector3.new(0.68, 0.26, 1.25), Col.MidnightBlack, Enum.Material.Metal, 0.2)
    G.Weld(jawPivot, lowerJaw, CFrame.new(0, -0.05, -0.68))

    -- Upper & Lower Fangs
    for _, s in ipairs({-1, 1}) do
        local fang = G.MakeWedge(headFolder, "UpperFang_" .. s, Vector3.new(0.08, 0.26, 0.10), Col.IceBlue, Enum.Material.SmoothPlastic, 0.1)
        G.Weld(snout, fang, CFrame.new(s * 0.28, -0.32, -0.38) * CFrame.Angles(math.rad(180), 0, 0))
    end

    -- Mouth Energy Core (Activates during Roar)
    local mouthCore = G.MakePart(headFolder, "MouthRoarCore", Enum.PartType.Ball, Vector3.new(0.38, 0.38, 0.38), Col.ElectricCyan, Enum.Material.Neon, 0, 0.85)
    G.Weld(cranium, mouthCore, CFrame.new(0, -0.22, -0.85))

    -- Two Glowing Cyan Eyes + Brow Ridges
    local eyes = {}
    for _, s in ipairs({-1, 1}) do
        local brow = G.MakePart(headFolder, "Brow_" .. s, Enum.PartType.Block, Vector3.new(0.26, 0.16, 0.52), Col.MidnightBlack, Enum.Material.Metal, 0.25)
        G.Weld(cranium, brow, CFrame.new(s * 0.48, 0.28, -0.35) * CFrame.Angles(0, math.rad(s * -12), math.rad(s * 18)))

        local eye = G.MakePart(headFolder, "CyanEye_" .. s, Enum.PartType.Ball, Vector3.new(0.22, 0.16, 0.28), Col.ElectricCyan, Enum.Material.Neon, 0, 0)
        G.Weld(cranium, eye, CFrame.new(s * 0.46, 0.14, -0.38))
        table.insert(eyes, eye)
    end

    -- Two Backward-Curved Dark Purple Antler Horns
    for _, s in ipairs({-1, 1}) do
        local h1 = G.MakePart(headFolder, "HornBase_" .. s, Enum.PartType.Cylinder, Vector3.new(1.1, 0.18, 0.18), Col.MidnightBlack, Enum.Material.Metal, 0.3)
        G.Weld(cranium, h1, CFrame.new(s * 0.42, 0.55, 0.65) * CFrame.Angles(math.rad(28), math.rad(s * 18), math.rad(90)))

        local h2 = G.MakeWedge(headFolder, "HornTip_" .. s, Vector3.new(0.14, 1.05, 0.16), Col.MysticViolet, Enum.Material.Metal, 0.3)
        G.Weld(cranium, h2, CFrame.new(s * 0.68, 0.88, 1.48) * CFrame.Angles(math.rad(-68), math.rad(s * 12), 0))
    end

    -- Long Flowing Whiskers (Left & Right, articulated with Motor6D)
    local whiskerMotors = {}
    for _, s in ipairs({-1, 1}) do
        local wRoot = G.MakePart(headFolder, "WhiskerRoot_" .. s, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.SoftLavender, Enum.Material.Neon, 0, 1)
        local wBaseC0 = CFrame.new(s * 0.42, -0.14, -1.45)
        local wMotor = G.CreateMotor(motorsFolder, "WhiskerMotor_" .. s, cranium, wRoot, wBaseC0, CFrame.new())
        table.insert(whiskerMotors, { motor = wMotor, baseC0 = wBaseC0, sign = s })

        for seg = 1, 4 do
            local wSeg = G.MakePart(
                headFolder, "Whisker_" .. s .. "_" .. seg, Enum.PartType.Cylinder,
                Vector3.new(0.62, 0.065 - seg * 0.01, 0.065 - seg * 0.01),
                (seg >= 3) and Col.ElectricCyan or Col.SoftLavender, Enum.Material.Neon, 0, 0.15
            )
            G.Weld(wRoot, wSeg, CFrame.new(s * (seg * 0.42), -seg * 0.12, seg * 0.32) * CFrame.Angles(0, math.rad(s * 35), math.rad(s * -12)))
        end
    end

    -- Flowing Celestial Mane around Neck/Head Base
    for i = 1, 8 do
        local ang = math.rad((i - 1) * 45)
        local mane = G.MakeWedge(headFolder, "ManeLock_" .. i, Vector3.new(0.18, 1.25, 0.28), (i % 2 == 0) and Col.MysticViolet or Col.MidnightBlack, Enum.Material.SmoothPlastic, 0.1)
        G.Weld(cranium, mane, CFrame.Angles(0, 0, ang) * CFrame.new(0, 0.62, 0.85) * CFrame.Angles(math.rad(-75), 0, 0))
    end

    return {
        Cranium = cranium,
        JawMotor = jawMotor,
        JawBaseC0 = jawBaseC0,
        MouthCore = mouthCore,
        Eyes = eyes,
        Whiskers = whiskerMotors
    }
end

-- Builds a Proportionate Eastern Dragon Leg with Curved Claws
function DragonBuilder.BuildLeg(legsFolder, parentSeg, motorsFolder, name, sign)
    local Col = DragonConfig.Colors
    local G = DragonGeometry

    local hip = G.MakePart(legsFolder, name .. "_Hip", Enum.PartType.Ball, Vector3.new(0.32, 0.32, 0.32), Col.DeepRoyalPurple, Enum.Material.Metal, 0.2)
    local baseC0 = CFrame.new(sign * 0.55, -0.25, 0)
    local motor = G.CreateMotor(motorsFolder, name .. "_Motor", parentSeg, hip, baseC0, CFrame.new())

    local upper = G.MakePart(legsFolder, name .. "_Upper", Enum.PartType.Cylinder, Vector3.new(0.85, 0.26, 0.26), Col.DeepRoyalPurple, Enum.Material.Metal, 0.2)
    G.Weld(hip, upper, CFrame.new(sign * 0.25, -0.35, 0.1) * CFrame.Angles(0, 0, math.rad(sign * 55)))

    local lower = G.MakePart(legsFolder, name .. "_Lower", Enum.PartType.Cylinder, Vector3.new(0.75, 0.20, 0.20), Col.MidnightBlack, Enum.Material.Metal, 0.25)
    G.Weld(hip, lower, CFrame.new(sign * 0.45, -0.82, -0.15) * CFrame.Angles(math.rad(25), 0, math.rad(sign * 80)))

    -- 3 Curved Ice-Blue Claws
    for c = -1, 1 do
        local claw = G.MakeWedge(legsFolder, name .. "_Claw_" .. c, Vector3.new(0.06, 0.32, 0.10), Col.IceBlue, Enum.Material.Metal, 0.35)
        G.Weld(hip, claw, CFrame.new(sign * 0.52 + c * 0.1, -1.18, -0.32) * CFrame.Angles(math.rad(135), 0, math.rad(c * 15)))
    end

    return { Motor = motor, BaseC0 = baseC0, Sign = sign }
end

-- ========================================================================= --
-- [MODULE 4] : DragonEffects (Subtle Aura, Particles, Trails, Chest Core)
-- ========================================================================= --
local DragonEffects = {}

function DragonEffects.Attach(fxFolder, headRig, chestSeg, tailSeg)
    local Col = DragonConfig.Colors

    -- Glowing Chest Core
    local chestCore = DragonGeometry.MakePart(fxFolder, "ChestSpiritCore", Enum.PartType.Ball, Vector3.new(0.52, 0.52, 0.52), Col.ElectricCyan, Enum.Material.Neon, 0, 0.1)
    DragonGeometry.Weld(chestSeg, chestCore, CFrame.new(0, -0.25, -0.35))

    local chestLight = Instance.new("PointLight", chestCore)
    chestLight.Name = "ChestCoreLight"
    chestLight.Color = Col.ElectricCyan
    chestLight.Range = 12
    chestLight.Brightness = 1.6

    local headLight = Instance.new("PointLight", headRig.Cranium)
    headLight.Name = "HeadVioletLight"
    headLight.Color = Col.MysticViolet
    headLight.Range = 11
    headLight.Brightness = 1.25

    -- Floating Spirit Particles along Body & Tail
    local emitters = {}
    for _, host in ipairs({chestSeg, tailSeg}) do
        local pe = Instance.new("ParticleEmitter", host)
        pe.Name = "SpiritParticles"
        pe.Texture = "rbxassetid://243660364"
        pe.Color = ColorSequence.new({
            ColorSequenceKeypoint.new(0, Col.ElectricCyan),
            ColorSequenceKeypoint.new(0.5, Col.MysticViolet),
            ColorSequenceKeypoint.new(1, Col.SoftLavender)
        })
        pe.Size = NumberSequence.new({
            NumberSequenceKeypoint.new(0, 0.18),
            NumberSequenceKeypoint.new(1, 0)
        })
        pe.Transparency = NumberSequence.new({
            NumberSequenceKeypoint.new(0, 0.15),
            NumberSequenceKeypoint.new(1, 1)
        })
        pe.Rate = 10
        pe.Speed = NumberRange.new(0.6, 1.6)
        pe.Lifetime = NumberRange.new(0.8, 1.5)
        pe.SpreadAngle = Vector2.new(180, 180)
        pe.LightEmission = 0.9
        table.insert(emitters, pe)
    end

    -- Controlled Energy Trail along Tail
    local a0 = Instance.new("Attachment", tailSeg); a0.Position = Vector3.new(0, 0.35, 0)
    local a1 = Instance.new("Attachment", tailSeg); a1.Position = Vector3.new(0, -0.35, 0)
    local trail = Instance.new("Trail", fxFolder)
    trail.Name = "DragonSpiritTrail"
    trail.Attachment0 = a0
    trail.Attachment1 = a1
    trail.Color = ColorSequence.new(Col.ElectricCyan, Col.MysticViolet)
    trail.Transparency = NumberSequence.new({
        NumberSequenceKeypoint.new(0, 0.3),
        NumberSequenceKeypoint.new(1, 1)
    })
    trail.Lifetime = 0.55
    trail.LightEmission = 0.85

    return {
        ChestCore = chestCore,
        ChestLight = chestLight,
        HeadLight = headLight,
        Emitters = emitters,
        Trail = trail
    }
end

function DragonEffects.Burst(part, color, count)
    if not part then return end
    local pe = Instance.new("ParticleEmitter", part)
    pe.Texture = "rbxassetid://243660364"
    pe.Color = ColorSequence.new(color, DragonConfig.Colors.IceBlue)
    pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.32), NumberSequenceKeypoint.new(1, 0) })
    pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.1), NumberSequenceKeypoint.new(1, 1) })
    pe.Rate = 0
    pe.Speed = NumberRange.new(3, 8)
    pe.Lifetime = NumberRange.new(0.4, 0.9)
    pe.SpreadAngle = Vector2.new(180, 180)
    pe.LightEmission = 1
    pe:Emit(count or 30)
    task.delay(1.0, function() if pe and pe.Parent then pe:Destroy() end end)
end

-- ========================================================================= --
-- [MODULE 5] : DragonController (6 Animations + Modular Assembly)
-- ========================================================================= --
local DragonController = {
    Active = nil
}

function DragonController.Summon(char)
    if DragonController.Active then
        DragonController.Dismiss(true)
    end

    local root = DragonGeometry.GetStableRoot(char)
    if not root then return end

    local Col = DragonConfig.Colors
    local G = DragonGeometry

    -- Modular Model Hierarchy
    local model = Instance.new("Model", char)
    model.Name = "ZAYN_EternalDragonSpirit"

    local fHead   = Instance.new("Folder", model); fHead.Name   = "DragonHead"
    local fBody   = Instance.new("Folder", model); fBody.Name   = "DragonBody"
    local fLegs   = Instance.new("Folder", model); fLegs.Name   = "DragonLegs"
    local fTail   = Instance.new("Folder", model); fTail.Name   = "DragonTailFins"
    local fMotors = Instance.new("Folder", model); fMotors.Name = "DragonRig"
    local fFX     = Instance.new("Folder", model); fFX.Name     = "SpiritEffects"

    local dragonAnchor = G.MakePart(model, "DragonAnchor", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.DeepRoyalPurple, Enum.Material.Metal, 0, 1)
    G.Weld(root, dragonAnchor, CFrame.new())

    -- Build 26 Overlapping Serpentine Segments (Zero Gaps)
    local segCount = DragonConfig.Body.SegmentCount
    local segments = {}
    for i = 1, segCount do
        local frac = (i - 1) / (segCount - 1)
        -- Taper smoothly from neck -> thick chest -> slender tail
        local radius = DragonConfig.Body.MaxRadius * (1 - frac * 0.78)
        if i <= 3 then radius = radius * (0.82 + i * 0.06) end

        local segCol = (i % 2 == 0) and Col.DeepRoyalPurple or Col.MidnightBlack
        local segPart = G.MakePart(
            fBody, "SpineSeg_" .. i, Enum.PartType.Ball,
            Vector3.new(radius * 2.0, radius * 1.85, radius * 2.45),
            segCol, Enum.Material.Metal, 0.2
        )
        local segMotor = G.CreateMotor(fMotors, "SpineMotor_" .. i, dragonAnchor, segPart, CFrame.new(), CFrame.new())

        -- Overlapping Dorsal Scale Ridge along back
        if i >= 2 and i <= segCount - 2 then
            local ridge = G.MakeWedge(
                fBody, "DorsalScale_" .. i,
                Vector3.new(radius * 0.35, radius * 0.95, radius * 1.1),
                (i % 3 == 0) and Col.ElectricCyan or Col.MysticViolet,
                (i % 3 == 0) and Enum.Material.Neon or Enum.Material.Metal,
                0.25, (i % 3 == 0) and 0.2 or 0
            )
            G.Weld(segPart, ridge, CFrame.new(0, radius * 0.92, 0.1) * CFrame.Angles(math.rad(-25), 0, 0))

            -- Belly Scale Plate (Soft Lavender/Violet underbelly)
            local belly = G.MakePart(
                fBody, "BellyScale_" .. i, Enum.PartType.Block,
                Vector3.new(radius * 1.15, radius * 0.32, radius * 1.2),
                Col.MysticViolet, Enum.Material.Metal, 0.15
            )
            G.Weld(segPart, belly, CFrame.new(0, -radius * 0.78, 0))
        end

        -- Three Elegant Tail Energy Fins on last 3 segments
        if i >= segCount - 2 then
            local finIdx = i - (segCount - 3)
            local finLen = 1.65 - (finIdx * 0.25)
            local fin = G.MakeWedge(
                fTail, "TailEnergyFin_" .. finIdx,
                Vector3.new(0.08, finLen, 0.55),
                (finIdx == 2) and Col.ElectricCyan or Col.MysticViolet,
                Enum.Material.Neon, 0, 0.2
            )
            G.Weld(segPart, fin, CFrame.new(0, 0.2, 0.55) * CFrame.Angles(math.rad(-70), 0, 0))
        end

        table.insert(segments, { Part = segPart, Motor = segMotor, Frac = frac })
    end

    -- Attach Detailed Head to Segment 1
    local headRig = DragonBuilder.BuildHead(fHead, segments[1].Part, fMotors)

    -- Attach 4 Proportionate Clawed Legs (Front on Seg 6, Hind on Seg 16)
    local legs = {
        DragonBuilder.BuildLeg(fLegs, segments[6].Part,  fMotors, "FrontLeftLeg",  -1),
        DragonBuilder.BuildLeg(fLegs, segments[6].Part,  fMotors, "FrontRightLeg",  1),
        DragonBuilder.BuildLeg(fLegs, segments[16].Part, fMotors, "HindLeftLeg",   -1),
        DragonBuilder.BuildLeg(fLegs, segments[16].Part, fMotors, "HindRightLeg",   1)
    }

    -- Attach Magical Effects (Chest Core on Seg 5, Tail Trail on Seg 26)
    local fx = DragonEffects.Attach(fFX, headRig, segments[5].Part, segments[segCount].Part)

    local state = {
        Model = model,
        Segments = segments,
        Head = headRig,
        Legs = legs,
        FX = fx,
        Mode = "SpiritSummon", -- SpiritSummon | IdleFloating | DragonRoar | SpiritCircle | SpiritFlight | SpiritDismiss
        Timer = 0,
        ModeElapsed = 0,
        RoarBurstDone = false,
        Conn = nil
    }

    -- Initial Summon Burst
    DragonEffects.Burst(segments[5].Part, Col.ElectricCyan, 35)
    DragonEffects.Burst(segments[1].Part, Col.MysticViolet, 25)

    -- Parametric 3D Spine Position Calculator for Each Mode
    local function evalSpinePoint(frac, mode, t, modeT)
        if mode == "SpiritCircle" then
            -- Controlled 360-degree circular orbit around the player
            local ang = (t * 1.9) - (frac * 3.4)
            local rad = 4.6
            local x = math.cos(ang) * rad
            local z = math.sin(ang) * rad
            local y = 1.6 + math.sin(ang * 2) * 1.4
            return Vector3.new(x, y, z)

        elseif mode == "SpiritFlight" then
            -- High gliding forward pose with flowing serpentine tail
            local x = math.sin(t * 3.5 - frac * 4.5) * (0.45 + frac * 1.1)
            local y = 4.2 + math.sin(t * 2.8 - frac * 3.0) * 0.55 - frac * 1.2
            local z = -1.2 + frac * 12.5
            return Vector3.new(x, y, z)

        else
            -- Default Majestic S-Shaped Floating Pose behind player:
            -- Head (frac=0) peeks above right shoulder; body coils behind back; tail curves below
            local wave = math.sin(t * 2.1 - frac * 4.2) * 0.32
            local sCurveX = 1.95 * math.cos(frac * math.pi * 1.85) + wave
            local sCurveY = 3.55 - (frac * 6.2) + math.sin(t * 1.8 - frac * 2.5) * 0.25
            local sCurveZ = 0.65 + math.sin(frac * math.pi) * 2.4 + (frac * 2.2)

            if mode == "DragonRoar" then
                -- Head rears up and leans slightly forward during Roar
                local roarPull = math.sin(math.min(1, modeT / DragonConfig.Timings.RoarDuration) * math.pi)
                if frac < 0.25 then
                    local headWeight = 1 - (frac / 0.25)
                    sCurveY += roarPull * 0.85 * headWeight
                    sCurveZ -= roarPull * 0.65 * headWeight
                end
            elseif mode == "SpiritSummon" then
                -- Emerges smoothly from behind the character
                local p = math.min(1, modeT / DragonConfig.Timings.SummonDuration)
                local ease = 1 - math.pow(1 - p, 3)
                sCurveZ += (1 - ease) * 3.0
                sCurveY -= (1 - ease) * 1.5
            end
            return Vector3.new(sCurveX, sCurveY, sCurveZ)
        end
    end

    state.Conn = RunService.RenderStepped:Connect(function(dt)
        if not model or not model.Parent or not root or not root.Parent then
            if state.Conn then state.Conn:Disconnect() end
            return
        end

        state.Timer += dt
        state.ModeElapsed += dt

        if state.Mode == "SpiritSummon" and state.ModeElapsed >= DragonConfig.Timings.SummonDuration then
            state.Mode = "IdleFloating"
            state.ModeElapsed = 0
        elseif state.Mode == "DragonRoar" and state.ModeElapsed >= DragonConfig.Timings.RoarDuration then
            state.Mode = "IdleFloating"
            state.ModeElapsed = 0
            state.RoarBurstDone = false
        end

        -- 1. Update All 26 Spine Segment Motor6Ds along Smooth 3D Curve
        local pts = {}
        for i = 1, segCount do
            pts[i] = evalSpinePoint(segments[i].Frac, state.Mode, state.Timer, state.ModeElapsed)
        end
        for i = 1, segCount do
            local curr = pts[i]
            local lookTarget
            if i == 1 then
                -- Head looks slightly forward/outward
                lookTarget = curr + (curr - pts[2]).Unit * 2.0
            else
                lookTarget = pts[i - 1]
            end
            if (lookTarget - curr).Magnitude > 0.001 then
                segments[i].Motor.C0 = CFrame.lookAt(curr, lookTarget)
            end
        end

        -- 2. Hinged Jaw & Chest Core Pulse during Dragon Roar
        local jawOpenDeg = 4 + math.sin(state.Timer * 2.2) * 3
        local chestBright = 1.6 + math.sin(state.Timer * 3.0) * 0.35
        if state.Mode == "DragonRoar" then
            local p = math.min(1, state.ModeElapsed / DragonConfig.Timings.RoarDuration)
            local roarCurve = math.sin(p * math.pi)
            jawOpenDeg = 4 + roarCurve * 44
            chestBright = 1.6 + roarCurve * 2.6
            headRig.MouthCore.Transparency = 0.85 - roarCurve * 0.80

            if p > 0.25 and not state.RoarBurstDone then
                state.RoarBurstDone = true
                DragonEffects.Burst(headRig.MouthCore, Col.ElectricCyan, 40)
                DragonEffects.Burst(fx.ChestCore, Col.IceBlue, 30)
            end
        else
            headRig.MouthCore.Transparency = 0.88
        end
        headRig.JawMotor.C0 = headRig.JawBaseC0 * CFrame.Angles(math.rad(-jawOpenDeg), 0, 0)
        fx.ChestLight.Brightness = chestBright

        -- 3. Animated Cyan Eye Glow & Flowing Whisker Sway
        local eyePulse = (state.Mode == "DragonRoar") and 0 or (0.05 + math.sin(state.Timer * 4) * 0.05)
        for _, eye in ipairs(headRig.Eyes) do eye.Transparency = eyePulse end
        for _, w in ipairs(headRig.Whiskers) do
            local sway = math.sin(state.Timer * 3.2 + w.sign) * 14
            w.motor.C0 = w.baseC0 * CFrame.Angles(math.rad(sway * 0.5), math.rad(sway), 0)
        end

        -- 4. Subtle Floating Leg Motion
        for idx, leg in ipairs(legs) do
            local legSway = math.sin(state.Timer * 2.4 + idx) * 10
            leg.Motor.C0 = leg.BaseC0 * CFrame.Angles(math.rad(legSway), 0, 0)
        end

        -- 5. Trail Control
        fx.Trail.Enabled = (state.Mode == "SpiritFlight" or state.Mode == "SpiritCircle" or state.Mode == "DragonRoar")
    end)

    DragonController.Active = state
end

function DragonController.SetMode(newMode)
    if not DragonController.Active then return end
    DragonController.Active.Mode = newMode
    DragonController.Active.ModeElapsed = 0
    DragonController.Active.RoarBurstDone = false
end

function DragonController.Dismiss(instant)
    local st = DragonController.Active
    if not st then return end
    DragonController.Active = nil

    if instant or not st.Model or not st.Model.Parent then
        if st.Conn then st.Conn:Disconnect() end
        if st.Model then st.Model:Destroy() end
        return
    end

    -- Spirit Dismiss: Dissolve into Particles & Clean Up
    st.Mode = "SpiritDismiss"
    DragonEffects.Burst(st.Segments[1].Part, DragonConfig.Colors.ElectricCyan, 35)
    DragonEffects.Burst(st.Segments[10].Part, DragonConfig.Colors.MysticViolet, 35)
    st.FX.Trail.Enabled = false
    for _, pe in ipairs(st.FX.Emitters) do pe.Enabled = false end

    for _, desc in ipairs(st.Model:GetDescendants()) do
        if desc:IsA("BasePart") then
            TweenService:Create(desc, TweenInfo.new(1.5, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
        elseif desc:IsA("PointLight") then
            TweenService:Create(desc, TweenInfo.new(1.2), { Brightness = 0 }):Play()
        end
    end

    task.delay(1.7, function()
        if st.Conn then st.Conn:Disconnect() end
        if st.Model and st.Model.Parent then st.Model:Destroy() end
    end)
end

-- ========================================================================= --
-- [COMPACT OBSIDIAN & CELESTIAL CYAN CONTROL BAR]
-- ========================================================================= --
local sg = Instance.new("ScreenGui", UI_PARENT)
sg.Name = "ZaynEternalDragonUI"
sg.ResetOnSpawn = false

local bar = Instance.new("Frame", sg)
bar.Size = UDim2.new(0, 412, 0, 78)
bar.Position = UDim2.new(0.5, -206, 0.04, 0)
bar.BackgroundColor3 = DragonConfig.Colors.MidnightBlack
bar.BackgroundTransparency = 0.06
Instance.new("UICorner", bar).CornerRadius = UDim.new(0, 14)
local stroke = Instance.new("UIStroke", bar)
stroke.Color = DragonConfig.Colors.ElectricCyan
stroke.Thickness = 1.5

local title = Instance.new("TextLabel", bar)
title.Size = UDim2.new(1, -30, 0, 26)
title.Position = UDim2.new(0, 12, 0, 2)
title.BackgroundTransparency = 1
title.Text = "🐉 ZAYN • ETERNAL DRAGON SPIRIT"
title.Font = Enum.Font.GothamBlack
title.TextSize = 10
title.TextColor3 = DragonConfig.Colors.ElectricCyan
title.TextXAlignment = Enum.TextXAlignment.Left

local closeBtn = Instance.new("TextButton", bar)
closeBtn.Size = UDim2.new(0, 24, 0, 24)
closeBtn.Position = UDim2.new(1, -28, 0, 3)
closeBtn.BackgroundTransparency = 1
closeBtn.Text = "✕"
closeBtn.Font = Enum.Font.GothamBold
closeBtn.TextSize = 12
closeBtn.TextColor3 = DragonConfig.Colors.IceBlue
closeBtn.MouseButton1Click:Connect(function()
    DragonController.Dismiss(true)
    sg:Destroy()
end)

-- Draggable Bar
local dragging, dragStart, startPos = false, nil, nil
title.InputBegan:Connect(function(ip)
    if ip.UserInputType == Enum.UserInputType.MouseButton1 or ip.UserInputType == Enum.UserInputType.Touch then
        dragging = true; dragStart = ip.Position; startPos = bar.Position
    end
end)
UserInputService.InputChanged:Connect(function(ip)
    if dragging and (ip.UserInputType == Enum.UserInputType.MouseMovement or ip.UserInputType == Enum.UserInputType.Touch) then
        local d = ip.Position - dragStart
        bar.Position = UDim2.new(startPos.X.Scale, startPos.X.Offset + d.X, startPos.Y.Scale, startPos.Y.Offset + d.Y)
    end
end)
UserInputService.InputEnded:Connect(function(ip)
    if ip.UserInputType == Enum.UserInputType.MouseButton1 or ip.UserInputType == Enum.UserInputType.Touch then
        dragging = false
    end
end)

local function addBtn(x, w, text, bgCol, txtCol, fn)
    local b = Instance.new("TextButton", bar)
    b.Size = UDim2.new(0, w, 0, 32)
    b.Position = UDim2.new(0, x, 0, 36)
    b.BackgroundColor3 = bgCol
    b.Text = text
    b.Font = Enum.Font.GothamBlack
    b.TextSize = 9
    b.TextColor3 = txtCol
    Instance.new("UICorner", b).CornerRadius = UDim.new(0, 8)
    b.MouseButton1Click:Connect(fn)
end

addBtn(10,  62, "SUMMON",  DragonConfig.Colors.MysticViolet,    Color3.fromRGB(255, 255, 255), function()
    if LocalPlayer.Character then DragonController.Summon(LocalPlayer.Character) end
end)
addBtn(77,  54, "IDLE",    DragonConfig.Colors.DeepRoyalPurple, DragonConfig.Colors.IceBlue, function()
    DragonController.SetMode("IdleFloating")
end)
addBtn(136, 56, "ROAR",    DragonConfig.Colors.ElectricCyan,    DragonConfig.Colors.MidnightBlack, function()
    DragonController.SetMode("DragonRoar")
end)
addBtn(197, 62, "CIRCLE",  Color3.fromRGB(82, 36, 155),         Color3.fromRGB(255, 255, 255), function()
    DragonController.SetMode("SpiritCircle")
end)
addBtn(264, 62, "FLIGHT",  Color3.fromRGB(32, 85, 165),         DragonConfig.Colors.IceBlue, function()
    DragonController.SetMode("SpiritFlight")
end)
addBtn(331, 70, "DISMISS", Color3.fromRGB(48, 18, 52),          DragonConfig.Colors.SoftLavender, function()
    DragonController.Dismiss(false)
end)

-- Auto-Summon on Execute
if LocalPlayer.Character then
    DragonController.Summon(LocalPlayer.Character)
end
