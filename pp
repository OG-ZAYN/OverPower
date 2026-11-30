-- ========================================================================= --
-- 🔱 PROJECT: ANANT SUDARSHAN CHAKRA V2 (COMPACT 4-AXIS COUNTER-ROTATING)   --
-- Diameter: ~7.5 Studs | 4 Independent Counter-Rotating Layers              --
-- Outer: CW | Middle Yantra: CCW | Inner Lotus: CW | Center Sapphire: CCW   --
-- Animations: Summon | Idle | Awakening | EnergyPulse | FastSpin | Dismiss  --
-- ========================================================================= --

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local TweenService = game:GetService("TweenService")
local UserInputService = game:GetService("UserInputService")
local CoreGui = game:GetService("CoreGui")

local LocalPlayer = Players.LocalPlayer
local UI_PARENT = (gethui and gethui()) or CoreGui

-- Cleanup Old Test UI
local oldGui = UI_PARENT:FindFirstChild("ZaynAnantSudarshanUI")
if oldGui then oldGui:Destroy() end

-- ========================================================================= --
-- [MODULE 1] : SudarshanConfig (Compact Proportions & Counter-Rotation)
-- ========================================================================= --
local SudarshanConfig = {
    Colors = {
        RoyalGold      = Color3.fromRGB(230, 174, 50),  -- #E6AE32
        BrightGold     = Color3.fromRGB(255, 222, 128), -- #FFDE80
        AntiqueGold    = Color3.fromRGB(178, 114, 22),  -- #B27216
        DeepGoldShadow = Color3.fromRGB(92, 54, 14),    -- #5C360E
        SapphireBlue   = Color3.fromRGB(18, 85, 195),   -- #1255C3
        RoyalBlue      = Color3.fromRGB(35, 115, 235),  -- #2373EB
        ElectricCyan   = Color3.fromRGB(85, 228, 255),  -- #55E4FF
        IceBlue        = Color3.fromRGB(190, 248, 255)  -- #BEF8FF
    },
    Dimensions = {
        HubRadius      = 0.62, -- 1.24 studs diameter
        InnerRadius    = 1.28, -- 2.56 studs diameter
        MiddleRadius   = 2.18, -- 4.36 studs diameter
        OuterRadius    = 3.12, -- 6.24 studs main ring (+0.62 blades = ~7.5 studs total)
        BladeCount     = 24
    },
    FollowOffset = {
        -- Sleekly positioned behind upper back/shoulders
        R15 = CFrame.new(0, 1.05, 1.85),
        R6  = CFrame.new(0, 1.20, 1.85)
    },
    RotationSpeeds = {
        Outer  = -42, -- Clockwise
        Middle =  34, -- Counter-clockwise (Ulta)
        Inner  = -58, -- Clockwise
        Hub    =  22  -- Counter-clockwise (Ulta)
    },
    Timings = {
        Summon      = 2.2,
        Awakening   = 2.6,
        EnergyPulse = 1.8,
        FastSpin    = 2.0,
        Dismiss     = 1.6
    }
}

-- ========================================================================= --
-- [MODULE 2] : SudarshanGeometry (R6/R15 + High-Detail 3D Ring Builders)
-- ========================================================================= --
local SudarshanGeometry = {}

function SudarshanGeometry.GetBackReference(char)
    if not char then return nil, "R15" end
    local uTorso = char:FindFirstChild("UpperTorso")
    if uTorso then return uTorso, "R15" end
    local torso = char:FindFirstChild("Torso")
    if torso then return torso, "R6" end
    return char:FindFirstChild("HumanoidRootPart"), "R15"
end

function SudarshanGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
    local p = Instance.new("Part")
    p.Name = name
    p.Shape = shape or Enum.PartType.Block
    p.Size = size
    p.Color = color
    p.Material = mat or Enum.Material.Metal
    p.Reflectance = refl or 0.32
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

function SudarshanGeometry.MakeWedge(parent, name, size, color, mat, refl, trans)
    local w = Instance.new("WedgePart")
    w.Name = name
    w.Size = size
    w.Color = color
    w.Material = mat or Enum.Material.Metal
    w.Reflectance = refl or 0.38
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

function SudarshanGeometry.Weld(p0, p1, c0)
    p1.CFrame = p0.CFrame * (c0 or CFrame.new())
    local w = Instance.new("Weld")
    w.Part0 = p0
    w.Part1 = p1
    w.C0 = c0 or CFrame.new()
    w.Parent = p1
    return w
end

function SudarshanGeometry.CreateMotor(parent, name, p0, p1, c0, c1)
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

-- Builds a Detailed Hollow 3D Ring with Dual Raised Bevels (Front & Back Depth)
function SudarshanGeometry.BuildDetailedRing(parent, axis, name, radius, width, depth, segs, mainCol, trimCol)
    local step = (2 * math.pi) / segs
    local chord = 2 * radius * math.sin(step * 0.5) + 0.025
    for i = 1, segs do
        local ang = (i - 1) * step
        local dir = CFrame.Angles(0, 0, ang)

        -- Recessed Main Ring Core
        local seg = SudarshanGeometry.MakePart(
            parent, name .. "_Seg" .. i, Enum.PartType.Block,
            Vector3.new(width, chord, depth),
            mainCol, Enum.Material.Metal, 0.32, 0
        )
        SudarshanGeometry.Weld(axis, seg, dir * CFrame.new(radius, 0, 0))

        -- Outer Polished Bevel Trim
        local trimOut = SudarshanGeometry.MakePart(
            parent, name .. "_TrimO" .. i, Enum.PartType.Block,
            Vector3.new(width * 0.28, chord * 0.96, depth + 0.05),
            trimCol, Enum.Material.Metal, 0.45, 0
        )
        SudarshanGeometry.Weld(axis, trimOut, dir * CFrame.new(radius + width * 0.34, 0, 0))

        -- Inner Polished Bevel Trim
        local trimIn = SudarshanGeometry.MakePart(
            parent, name .. "_TrimI" .. i, Enum.PartType.Block,
            Vector3.new(width * 0.24, chord * 0.94, depth + 0.04),
            trimCol, Enum.Material.Metal, 0.42, 0
        )
        SudarshanGeometry.Weld(axis, trimIn, dir * CFrame.new(radius - width * 0.34, 0, 0))
    end
end

-- ========================================================================= --
-- [MODULE 3] : SudarshanBuilder (4 Independent Counter-Rotating Assemblies)
-- ========================================================================= --
local SudarshanBuilder = {}

function SudarshanBuilder.BuildCompleteChakra(model, rootPart, animFolder)
    local Col = SudarshanConfig.Colors
    local Dim = SudarshanConfig.Dimensions
    local G = SudarshanGeometry

    local fHub    = Instance.new("Folder", model); fHub.Name    = "CentralHub"
    local fInner  = Instance.new("Folder", model); fInner.Name  = "InnerRing"
    local fMiddle = Instance.new("Folder", model); fMiddle.Name = "MiddleRing"
    local fOuter  = Instance.new("Folder", model); fOuter.Name  = "OuterRing"
    local fRear   = Instance.new("Folder", model); fRear.Name   = "RearStructure"

    -- 4 Separate Independent Motor6D Axes (For Counter-Rotation!)
    local hubAxis = G.MakePart(model, "HubAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
    local hubMotor = G.CreateMotor(animFolder, "HubSpinMotor", rootPart, hubAxis, CFrame.new(), CFrame.new())

    local innerAxis = G.MakePart(model, "InnerAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
    local innerMotor = G.CreateMotor(animFolder, "InnerSpinMotor", rootPart, innerAxis, CFrame.new(), CFrame.new())

    local midAxis = G.MakePart(model, "MiddleAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
    local midMotor = G.CreateMotor(animFolder, "MiddleSpinMotor", rootPart, midAxis, CFrame.new(), CFrame.new())

    local outerAxis = G.MakePart(model, "OuterAxis", Enum.PartType.Ball, Vector3.new(0.15, 0.15, 0.15), Col.RoyalGold, Enum.Material.Metal, 0, 1)
    local outerMotor = G.CreateMotor(animFolder, "OuterSpinMotor", rootPart, outerAxis, CFrame.new(), CFrame.new())

    local animRefs = {
        HubAxis = hubAxis,       HubMotor = hubMotor,
        InnerAxis = innerAxis,   InnerMotor = innerMotor,
        MidAxis = midAxis,       MidMotor = midMotor,
        OuterAxis = outerAxis,   OuterMotor = outerMotor,
        EnergyChannels = {},
        BladeGlowEdges = {},
        SapphireCore = nil
    }

    -- ===================================================================== --
    -- LAYER 1 : CENTRAL DIVINE HUB (Rotates Counter-Clockwise Slowly)
    -- ===================================================================== --
    local centerDisc = G.MakePart(fHub, "CenterDisc", Enum.PartType.Cylinder, Vector3.new(0.32, Dim.HubRadius * 2, Dim.HubRadius * 2), Col.RoyalGold, Enum.Material.Metal, 0.4)
    G.Weld(hubAxis, centerDisc, CFrame.Angles(0, math.rad(90), 0))

    local innerBorder = G.MakePart(fHub, "InnerBorder", Enum.PartType.Cylinder, Vector3.new(0.36, Dim.HubRadius * 1.62, Dim.HubRadius * 1.62), Col.AntiqueGold, Enum.Material.Foil, 0.28)
    G.Weld(hubAxis, innerBorder, CFrame.Angles(0, math.rad(90), 0))

    local gemBezel = G.MakePart(fHub, "GemBezel", Enum.PartType.Cylinder, Vector3.new(0.39, Dim.HubRadius * 1.18, Dim.HubRadius * 1.18), Col.BrightGold, Enum.Material.Metal, 0.48)
    G.Weld(hubAxis, gemBezel, CFrame.Angles(0, math.rad(90), 0))

    -- 12 Fine Floral Lotus Petals around Central Sapphire (Front & Back)
    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local petal = G.MakeWedge(fHub, "HubPetal_" .. i, Vector3.new(0.37, 0.24, 0.12), Col.BrightGold, Enum.Material.Metal, 0.45)
        G.Weld(hubAxis, petal, CFrame.Angles(0, 0, ang) * CFrame.new(0, 0.46, 0) * CFrame.Angles(0, math.rad(90), 0))
    end

    -- Luminous Cyan Halo Ring around Sapphire
    local hubHalo = G.MakePart(fHub, "HubEnergyHalo", Enum.PartType.Cylinder, Vector3.new(0.41, 0.62, 0.62), Col.ElectricCyan, Enum.Material.Neon, 0, 0.30)
    G.Weld(hubAxis, hubHalo, CFrame.Angles(0, math.rad(90), 0))

    -- Dual-Sided Faceted Blue Sapphire Gemstones (Front & Rear)
    local sapphireFront = G.MakePart(fHub, "SapphireGem", Enum.PartType.Ball, Vector3.new(0.50, 0.50, 0.24), Col.SapphireBlue, Enum.Material.Glass, 0.7, 0.05)
    G.Weld(hubAxis, sapphireFront, CFrame.new(0, 0, 0.12))

    local sapphireRear = G.MakePart(fRear, "RearHub", Enum.PartType.Ball, Vector3.new(0.50, 0.50, 0.24), Col.SapphireBlue, Enum.Material.Glass, 0.7, 0.05)
    G.Weld(hubAxis, sapphireRear, CFrame.new(0, 0, -0.12))

    local sapphireCore = G.MakePart(fHub, "SapphireInnerGlow", Enum.PartType.Ball, Vector3.new(0.28, 0.28, 0.43), Col.ElectricCyan, Enum.Material.Neon, 0, 0.15)
    G.Weld(hubAxis, sapphireCore)
    animRefs.SapphireCore = sapphireCore

    -- ===================================================================== --
    -- LAYER 2 : INNER SACRED LOTUS RING (Rotates Clockwise)
    -- ===================================================================== --
    G.BuildDetailedRing(fInner, innerAxis, "InnerGoldRing", Dim.InnerRadius, 0.26, 0.24, 24, Col.RoyalGold, Col.BrightGold)

    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local dir = CFrame.Angles(0, 0, ang)

        -- Ornate Radial Spoke + Thin Cyan Energy Groove
        local spoke = G.MakePart(fInner, "InnerSpoke_" .. i, Enum.PartType.Block, Vector3.new(0.09, 0.64, 0.20), Col.AntiqueGold, Enum.Material.Metal, 0.32)
        G.Weld(innerAxis, spoke, dir * CFrame.new(0, 0.92, 0))

        local groove = G.MakePart(fInner, "InnerGroove_" .. i, Enum.PartType.Block, Vector3.new(0.032, 0.56, 0.24), Col.ElectricCyan, Enum.Material.Neon, 0, 0.52)
        G.Weld(innerAxis, groove, dir * CFrame.new(0, 0.92, 0))
        table.insert(animRefs.EnergyChannels, groove)

        -- Double-Layered Lotus Motif on Inner Ring
        local petal = G.MakeWedge(fInner, "LotusMotif_" .. i, Vector3.new(0.26, 0.30, 0.16), Col.BrightGold, Enum.Material.Metal, 0.44)
        G.Weld(innerAxis, petal, dir * CFrame.new(0, Dim.InnerRadius + 0.18, 0) * CFrame.Angles(0, math.rad(90), 0))

        if i % 2 == 1 then
            local gem = G.MakePart(fInner, "InnerSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.14, 0.14, 0.29), Col.SapphireBlue, Enum.Material.Glass, 0.65)
            G.Weld(innerAxis, gem, dir * CFrame.new(0, Dim.InnerRadius, 0))
        end
    end

    -- ===================================================================== --
    -- LAYER 3 : MIDDLE SACRED YANTRA RING (Rotates Counter-Clockwise / ULTA!)
    -- ===================================================================== --
    G.BuildDetailedRing(fMiddle, midAxis, "GeometricRing", Dim.MiddleRadius, 0.32, 0.27, 28, Col.AntiqueGold, Col.RoyalGold)

    -- 16 Interlocking Sacred Yantra Triangles & Diamond Medallions
    for i = 1, 16 do
        local ang = math.rad((i - 1) * 22.5)
        local dir = CFrame.Angles(0, 0, ang)

        -- Crossed Sacred Geometry Struts (Creates Star Mandala Pattern while spinning ulta!)
        local strutL = G.MakePart(fMiddle, "YantraStrutL_" .. i, Enum.PartType.Block, Vector3.new(0.075, 0.92, 0.22), Col.RoyalGold, Enum.Material.Metal, 0.38)
        G.Weld(midAxis, strutL, dir * CFrame.new(0, 1.72, 0) * CFrame.Angles(0, 0, math.rad(26)))

        local strutR = G.MakePart(fMiddle, "YantraStrutR_" .. i, Enum.PartType.Block, Vector3.new(0.075, 0.92, 0.22), Col.AntiqueGold, Enum.Material.Metal, 0.32)
        G.Weld(midAxis, strutR, dir * CFrame.new(0, 1.72, 0) * CFrame.Angles(0, 0, math.rad(-26)))

        -- Raised Diamond Medallion + Royal Blue Sapphire Gem
        local diamond = G.MakePart(fMiddle, "MidDiamond_" .. i, Enum.PartType.Block, Vector3.new(0.20, 0.20, 0.31), Col.BrightGold, Enum.Material.Metal, 0.45)
        G.Weld(midAxis, diamond, dir * CFrame.new(0, Dim.MiddleRadius, 0) * CFrame.Angles(0, 0, math.rad(45)))

        if i % 2 == 0 then
            local gem = G.MakePart(fMiddle, "MidSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.16, 0.16, 0.34), Col.RoyalBlue, Enum.Material.Glass, 0.68)
            G.Weld(midAxis, gem, dir * CFrame.new(0, Dim.MiddleRadius, 0))
        end
    end

    -- ===================================================================== --
    -- LAYER 4 : OUTER DIVINE BLADE RING (24 Curved 3D Blades, Rotates CW)
    -- ===================================================================== --
    G.BuildDetailedRing(fOuter, outerAxis, "MainOuterRing", Dim.OuterRadius, 0.34, 0.30, 36, Col.RoyalGold, Col.BrightGold)

    -- 12 Reinforced Structural Spokes + Cyan Energy Lines
    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local dir = CFrame.Angles(0, 0, ang)

        local bar = G.MakePart(fRear, "SupportGeometry_" .. i, Enum.PartType.Block, Vector3.new(0.11, 0.92, 0.23), Col.DeepGoldShadow, Enum.Material.Metal, 0.28)
        G.Weld(outerAxis, bar, dir * CFrame.new(0, 2.65, 0))

        local cLine = G.MakePart(fOuter, "OuterEnergyLine_" .. i, Enum.PartType.Block, Vector3.new(0.035, 0.82, 0.27), Col.ElectricCyan, Enum.Material.Neon, 0, 0.58)
        G.Weld(outerAxis, cLine, dir * CFrame.new(0, 2.65, 0))
        table.insert(animRefs.EnergyChannels, cLine)
    end

    -- 24 PRIMARY RADIAL BLADE UNITS (Blade01 .. Blade24)
    local bCount = Dim.BladeCount
    for i = 1, bCount do
        local ang = math.rad((i - 1) * (360 / bCount))
        local dir = CFrame.Angles(0, 0, ang)
        local bladeBase = dir * CFrame.new(0, Dim.OuterRadius + 0.38, 0) * CFrame.Angles(0, 0, math.rad(-15))

        local bModel = Instance.new("Model", fOuter)
        bModel.Name = string.format("Blade%02d", i)

        local bLen   = 0.62
        local bHalfW = 0.17
        local bThick = 0.16

        -- Left Metallic Bevel (Royal Gold)
        local bLeft = G.MakeWedge(bModel, "BladeBevelL", Vector3.new(bThick, bLen, bHalfW), Col.RoyalGold, Enum.Material.Metal, 0.42)
        G.Weld(outerAxis, bLeft, bladeBase * CFrame.new(-bHalfW * 0.5, 0, 0) * CFrame.Angles(0, math.rad(90), 0))

        -- Right Polished Cutting Edge (Bright Gold)
        local bRight = G.MakeWedge(bModel, "BladeEdgeR", Vector3.new(bThick, bLen, bHalfW), Col.BrightGold, Enum.Material.Metal, 0.50)
        G.Weld(outerAxis, bRight, bladeBase * CFrame.new(bHalfW * 0.5, 0, 0) * CFrame.Angles(0, math.rad(-90), 0))

        -- Raised Central Antique Gold Spine Ridge (Front & Back)
        local ridge = G.MakePart(bModel, "CentralRidge", Enum.PartType.Block, Vector3.new(0.055, 0.46, 0.21), Col.AntiqueGold, Enum.Material.Metal, 0.35)
        G.Weld(outerAxis, ridge, bladeBase * CFrame.new(0, -0.04, 0))

        -- Subtle Cyan Glowing Edge Accent (Lights up on Awakening & Pulse)
        local glowEdge = G.MakePart(bModel, "EdgeGlow", Enum.PartType.Block, Vector3.new(0.028, 0.44, 0.18), Col.ElectricCyan, Enum.Material.Neon, 0, 0.72)
        G.Weld(outerAxis, glowEdge, bladeBase * CFrame.new(bHalfW * 0.42, 0.03, 0))
        table.insert(animRefs.BladeGlowEdges, glowEdge)

        -- Secondary Ornamental Detail between Blades + Tiny Sapphire Inset
        local midAng = ang + math.rad(360 / (bCount * 2))
        local midDir = CFrame.Angles(0, 0, midAng)
        local secRidge = G.MakePart(fOuter, "BladeDetails_" .. i, Enum.PartType.Block, Vector3.new(0.07, 0.24, 0.33), Col.AntiqueGold, Enum.Material.Metal, 0.35)
        G.Weld(outerAxis, secRidge, midDir * CFrame.new(0, Dim.OuterRadius, 0))

        if i % 2 == 1 then
            local tinyGem = G.MakePart(fOuter, "OuterSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.11, 0.11, 0.35), Col.SapphireBlue, Enum.Material.Glass, 0.68)
            G.Weld(outerAxis, tinyGem, midDir * CFrame.new(0, Dim.OuterRadius, 0))
        end
    end

    return animRefs
end

-- ========================================================================= --
-- [MODULE 4] : SudarshanEffects (Controlled Gold Aura, Cyan Glow & Trails)
-- ========================================================================= --
local SudarshanEffects = {}

function SudarshanEffects.Attach(fxFolder, animRefs)
    local Col = SudarshanConfig.Colors
    local axis = animRefs.OuterAxis

    local goldLight = Instance.new("PointLight", axis)
    goldLight.Name = "GoldenAura"
    goldLight.Color = Col.BrightGold
    goldLight.Range = 11
    goldLight.Brightness = 1.25

    local cyanLight = Instance.new("PointLight", animRefs.SapphireCore)
    cyanLight.Name = "CyanGlow"
    cyanLight.Color = Col.ElectricCyan
    cyanLight.Range = 8
    cyanLight.Brightness = 1.15

    local goldDust = Instance.new("ParticleEmitter", axis)
    goldDust.Name = "Particles"
    goldDust.Texture = "rbxassetid://243660364"
    goldDust.Color = ColorSequence.new(Col.BrightGold, Col.RoyalGold)
    goldDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.11), NumberSequenceKeypoint.new(1, 0) })
    goldDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.2), NumberSequenceKeypoint.new(1, 1) })
    goldDust.Rate = 8
    goldDust.Speed = NumberRange.new(0.6, 1.8)
    goldDust.Lifetime = NumberRange.new(0.7, 1.4)
    goldDust.SpreadAngle = Vector2.new(180, 180)
    goldDust.LightEmission = 0.85

    local cyanSparks = Instance.new("ParticleEmitter", animRefs.SapphireCore)
    cyanSparks.Name = "BlueSparks"
    cyanSparks.Texture = "rbxassetid://243660364"
    cyanSparks.Color = ColorSequence.new(Col.ElectricCyan, Col.IceBlue)
    cyanSparks.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.09), NumberSequenceKeypoint.new(1, 0) })
    cyanSparks.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
    cyanSparks.Rate = 4
    cyanSparks.Speed = NumberRange.new(1.2, 2.8)
    cyanSparks.Lifetime = NumberRange.new(0.5, 0.9)
    cyanSparks.SpreadAngle = Vector2.new(180, 180)
    cyanSparks.LightEmission = 1

    -- 4 Circumferential Energy Trails on Outer Ring
    local trails = {}
    local rOut = SudarshanConfig.Dimensions.OuterRadius + 0.45
    for i = 1, 4 do
        local ang = math.rad((i - 1) * 90)
        local tNode = SudarshanGeometry.MakePart(fxFolder, "TrailNode_" .. i, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.ElectricCyan, Enum.Material.Neon, 0, 1)
        SudarshanGeometry.Weld(axis, tNode, CFrame.Angles(0, 0, ang) * CFrame.new(0, rOut, 0))
        local a0 = Instance.new("Attachment", tNode); a0.Position = Vector3.new(0, 0.18, 0)
        local a1 = Instance.new("Attachment", tNode); a1.Position = Vector3.new(0, -0.18, 0)
        local tr = Instance.new("Trail", fxFolder)
        tr.Name = "EnergyTrails_" .. i
        tr.Attachment0 = a0
        tr.Attachment1 = a1
        tr.Color = ColorSequence.new(Col.BrightGold, Col.ElectricCyan)
        tr.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.25), NumberSequenceKeypoint.new(1, 1) })
        tr.Lifetime = 0.30
        tr.LightEmission = 1
        tr.Enabled = false
        table.insert(trails, tr)
    end

    return {
        GoldLight = goldLight,
        CyanLight = cyanLight,
        GoldDust = goldDust,
        CyanSparks = cyanSparks,
        Trails = trails
    }
end

function SudarshanEffects.Burst(part, col, count)
    if not part then return end
    local pe = Instance.new("ParticleEmitter", part)
    pe.Texture = "rbxassetid://243660364"
    pe.Color = ColorSequence.new(col, SudarshanConfig.Colors.IceBlue)
    pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.26), NumberSequenceKeypoint.new(1, 0) })
    pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.1), NumberSequenceKeypoint.new(1, 1) })
    pe.Rate = 0
    pe.Speed = NumberRange.new(3, 8)
    pe.Lifetime = NumberRange.new(0.4, 0.8)
    pe.SpreadAngle = Vector2.new(180, 180)
    pe.LightEmission = 1
    pe:Emit(count or 28)
    task.delay(0.9, function() if pe and pe.Parent then pe:Destroy() end end)
end

-- ========================================================================= --
-- [MODULE 5 & 6] : SudarshanAnimation (4-Axis Counter-Spin) & Controller
-- ========================================================================= --
local SudarshanController = {
    Active = nil
}

function SudarshanController.Equip(char)
    if SudarshanController.Active then
        SudarshanController.Unequip(true)
    end

    local backRef, rigType = SudarshanGeometry.GetBackReference(char)
    if not backRef then return end

    local Col = SudarshanConfig.Colors
    local G = SudarshanGeometry

    local model = Instance.new("Model", char)
    model.Name = "SudarshanChakra"

    local fRoot = Instance.new("Folder", model); fRoot.Name = "Root"
    local fFX   = Instance.new("Folder", model); fFX.Name   = "DivineEffects"
    local fAnim = Instance.new("Folder", model); fAnim.Name = "AnimationController"

    local rootPart = G.MakePart(fRoot, "RootPart", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.RoyalGold, Enum.Material.Metal, 0, 1)
    local baseOffset = SudarshanConfig.FollowOffset[rigType] or SudarshanConfig.FollowOffset.R15
    local backMotor = G.CreateMotor(fRoot, "BackAttachment", backRef, rootPart, baseOffset, CFrame.new())

    local animRefs = SudarshanBuilder.BuildCompleteChakra(model, rootPart, fAnim)
    local fx       = SudarshanEffects.Attach(fFX, animRefs)

    local state = {
        Model = model,
        BackMotor = backMotor,
        BaseOffset = baseOffset,
        Refs = animRefs,
        FX = fx,
        Mode = "Summon",
        Angles = { Outer = 0, Middle = 0, Inner = 0, Hub = 0 },
        Timer = 0,
        ModeElapsed = 0,
        PulseFired = false,
        Conn = nil
    }

    SudarshanEffects.Burst(animRefs.SapphireCore, Col.BrightGold, 30)

    state.Conn = RunService.RenderStepped:Connect(function(dt)
        if not model or not model.Parent or not backRef or not backRef.Parent then
            if state.Conn then state.Conn:Disconnect() end
            return
        end

        state.Timer += dt
        state.ModeElapsed += dt

        if state.Mode == "Summon" and state.ModeElapsed >= SudarshanConfig.Timings.Summon then
            state.Mode = "IdleRotation"; state.ModeElapsed = 0
        elseif state.Mode == "Awakening" and state.ModeElapsed >= SudarshanConfig.Timings.Awakening then
            state.Mode = "IdleRotation"; state.ModeElapsed = 0; state.PulseFired = false
        elseif state.Mode == "EnergyPulse" and state.ModeElapsed >= SudarshanConfig.Timings.EnergyPulse then
            state.Mode = "IdleRotation"; state.ModeElapsed = 0; state.PulseFired = false
        elseif state.Mode == "FastSpin" and state.ModeElapsed >= SudarshanConfig.Timings.FastSpin then
            state.Mode = "IdleRotation"; state.ModeElapsed = 0
        end

        local t = state.Timer
        local mt = state.ModeElapsed

        local speedMult = 1.0
        local hoverY = math.sin(t * 2.0) * 0.10
        local trailsOn = false
        local goldBright = 1.25 + math.sin(t * 2.2) * 0.20
        local cyanBright = 1.15 + math.sin(t * 3.0) * 0.25
        local channelTrans = 0.55
        local bladeGlowTrans = 0.72

        if state.Mode == "Summon" then
            local p = math.min(1, mt / SudarshanConfig.Timings.Summon)
            local ease = 1 - math.pow(1 - p, 3)
            speedMult = 3.5 * (1 - ease) + 1.0
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY - (1 - ease) * 0.6, (1 - ease) * 0.9)
            goldBright = 2.0 * math.sin(p * math.pi) + 1.25

        elseif state.Mode == "Awakening" then
            local p = math.min(1, mt / SudarshanConfig.Timings.Awakening)
            local curve = math.sin(p * math.pi)
            speedMult = 1.0 + curve * 3.2
            trailsOn = curve > 0.35
            goldBright = 1.25 + curve * 1.6
            cyanBright = 1.15 + curve * 2.0
            channelTrans = 0.55 - curve * 0.50
            bladeGlowTrans = 0.72 - curve * 0.65

            if p > 0.25 and not state.PulseFired then
                state.PulseFired = true
                SudarshanEffects.Burst(animRefs.SapphireCore, Col.ElectricCyan, 32)
            end
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)

        elseif state.Mode == "EnergyPulse" then
            local p = math.min(1, mt / SudarshanConfig.Timings.EnergyPulse)
            local curve = math.sin(p * math.pi)
            speedMult = 1.0 + curve * 1.5
            cyanBright = 1.15 + curve * 2.4
            channelTrans = 0.55 - curve * 0.52
            bladeGlowTrans = (p > 0.45) and (0.72 - curve * 0.68) or 0.72

            if not state.PulseFired then
                state.PulseFired = true
                SudarshanEffects.Burst(animRefs.SapphireCore, Col.ElectricCyan, 35)
                local wave = G.MakePart(fFX, "SacredPulseWave", Enum.PartType.Cylinder, Vector3.new(0.12, 1.5, 1.5), Col.ElectricCyan, Enum.Material.Neon, 0, 0.2)
                G.Weld(animRefs.OuterAxis, wave, CFrame.Angles(0, math.rad(90), 0))
                local tw = TweenService:Create(wave, TweenInfo.new(0.8, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
                    Size = Vector3.new(0.06, 12, 12),
                    Transparency = 1
                })
                tw:Play()
                tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
            end
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)

        elseif state.Mode == "FastSpin" then
            local p = math.min(1, mt / SudarshanConfig.Timings.FastSpin)
            local curve = math.sin(p * math.pi)
            speedMult = 1.0 + curve * 8.5
            trailsOn = true
            goldBright = 1.25 + curve * 1.2
            bladeGlowTrans = 0.72 - curve * 0.55
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)

        else
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)
        end

        -- 4-AXIS INDEPENDENT COUNTER-ROTATION (Outer CW, Middle CCW, Inner CW, Hub CCW)
        local spd = SudarshanConfig.RotationSpeeds
        state.Angles.Outer  = (state.Angles.Outer  + dt * spd.Outer  * speedMult) % 360
        state.Angles.Middle = (state.Angles.Middle + dt * spd.Middle * speedMult) % 360
        state.Angles.Inner  = (state.Angles.Inner  + dt * spd.Inner  * speedMult) % 360
        state.Angles.Hub    = (state.Angles.Hub    + dt * spd.Hub    * speedMult) % 360

        animRefs.OuterMotor.C0 = CFrame.Angles(0, 0, math.rad(state.Angles.Outer))
        animRefs.MidMotor.C0   = CFrame.Angles(0, 0, math.rad(state.Angles.Middle))
        animRefs.InnerMotor.C0 = CFrame.Angles(0, 0, math.rad(state.Angles.Inner))
        animRefs.HubMotor.C0   = CFrame.Angles(0, 0, math.rad(state.Angles.Hub))

        if state.Mode ~= "Dismiss" then
            for _, ch in ipairs(animRefs.EnergyChannels) do ch.Transparency = channelTrans end
            for _, be in ipairs(animRefs.BladeGlowEdges) do be.Transparency = bladeGlowTrans end
        end
        fx.GoldLight.Brightness = goldBright
        fx.CyanLight.Brightness = cyanBright
        for _, tr in ipairs(fx.Trails) do tr.Enabled = trailsOn end
    end)

    SudarshanController.Active = state
end

function SudarshanController.SetMode(newMode)
    if not SudarshanController.Active then return end
    SudarshanController.Active.Mode = newMode
    SudarshanController.Active.ModeElapsed = 0
    SudarshanController.Active.PulseFired = false
end

function SudarshanController.Unequip(instant)
    local st = SudarshanController.Active
    if not st then return end
    SudarshanController.Active = nil

    if instant or not st.Model or not st.Model.Parent then
        if st.Conn then st.Conn:Disconnect() end
        if st.Model then st.Model:Destroy() end
        return
    end

    st.Mode = "Dismiss"
    SudarshanEffects.Burst(st.Refs.SapphireCore, SudarshanConfig.Colors.BrightGold, 30)
    st.FX.GoldDust.Enabled = false
    st.FX.CyanSparks.Enabled = false
    for _, tr in ipairs(st.FX.Trails) do tr.Enabled = false end

    for _, desc in ipairs(st.Model:GetDescendants()) do
        if desc:IsA("BasePart") then
            TweenService:Create(desc, TweenInfo.new(1.2, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
        elseif desc:IsA("PointLight") then
            TweenService:Create(desc, TweenInfo.new(1.0), { Brightness = 0 }):Play()
        end
    end

    task.delay(1.4, function()
        if st.Conn then st.Conn:Disconnect() end
        if st.Model and st.Model.Parent then st.Model:Destroy() end
    end)
end

-- ========================================================================= --
-- [COMPACT OBSIDIAN & ROYAL GOLD CONTROL BAR]
-- ========================================================================= --
local sg = Instance.new("ScreenGui", UI_PARENT)
sg.Name = "ZaynAnantSudarshanUI"
sg.ResetOnSpawn = false

local bar = Instance.new("Frame", sg)
bar.Size = UDim2.new(0, 444, 0, 78)
bar.Position = UDim2.new(0.5, -222, 0.04, 0)
bar.BackgroundColor3 = Color3.fromRGB(14, 12, 18)
bar.BackgroundTransparency = 0.06
Instance.new("UICorner", bar).CornerRadius = UDim.new(0, 14)
local stroke = Instance.new("UIStroke", bar)
stroke.Color = SudarshanConfig.Colors.RoyalGold
stroke.Thickness = 1.5

local title = Instance.new("TextLabel", bar)
title.Size = UDim2.new(1, -30, 0, 26)
title.Position = UDim2.new(0, 12, 0, 2)
title.BackgroundTransparency = 1
title.Text = "🔱 ZAYN • ANANT SUDARSHAN CHAKRA V2"
title.Font = Enum.Font.GothamBlack
title.TextSize = 10
title.TextColor3 = SudarshanConfig.Colors.BrightGold
title.TextXAlignment = Enum.TextXAlignment.Left

local closeBtn = Instance.new("TextButton", bar)
closeBtn.Size = UDim2.new(0, 24, 0, 24)
closeBtn.Position = UDim2.new(1, -28, 0, 3)
closeBtn.BackgroundTransparency = 1
closeBtn.Text = "✕"
closeBtn.Font = Enum.Font.GothamBold
closeBtn.TextSize = 12
closeBtn.TextColor3 = SudarshanConfig.Colors.BrightGold
closeBtn.MouseButton1Click:Connect(function()
    SudarshanController.Unequip(true)
    sg:Destroy()
end)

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

addBtn(10,  62, "SUMMON",    SudarshanConfig.Colors.RoyalGold,    Color3.fromRGB(18, 12, 6), function()
    if LocalPlayer.Character then SudarshanController.Equip(LocalPlayer.Character) end
end)
addBtn(77,  54, "IDLE",      SudarshanConfig.Colors.AntiqueGold,  Color3.fromRGB(255, 248, 225), function()
    SudarshanController.SetMode("IdleRotation")
end)
addBtn(136, 76, "AWAKENING", SudarshanConfig.Colors.SapphireBlue, Color3.fromRGB(255, 255, 255), function()
    SudarshanController.SetMode("Awakening")
end)
addBtn(217, 66, "PULSE",     SudarshanConfig.Colors.ElectricCyan, Color3.fromRGB(10, 18, 32), function()
    SudarshanController.SetMode("EnergyPulse")
end)
addBtn(288, 72, "FAST SPIN", SudarshanConfig.Colors.BrightGold,   Color3.fromRGB(18, 12, 6), function()
    SudarshanController.SetMode("FastSpin")
end)
addBtn(365, 68, "DISMISS",   Color3.fromRGB(58, 24, 24),          SudarshanConfig.Colors.BrightGold, function()
    SudarshanController.Unequip(false)
end)

-- Auto-Equip on Execute
if LocalPlayer.Character then
    SudarshanController.Equip(LocalPlayer.Character)
end
