-- ========================================================================= --
-- 🔱 PROJECT: ANANT SUDARSHAN CHAKRA – THE DIVINE WHEEL OF ETERNITY         --
-- Edition: Divine Gold + Sapphire Blue | Diameter: ~12 Studs | 24 3D Blades --
-- Hierarchy: SudarshanChakra -> Root, CentralHub, InnerRing, MiddleRing,    --
--            OuterRing (Blade01..Blade24), RearStructure, DivineEffects     --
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
-- [MODULE 1] : SudarshanConfig (Exact Hex Palette, Proportions & Timings)
-- ========================================================================= --
local SudarshanConfig = {
    Colors = {
        RoyalGold      = Color3.fromRGB(230, 174, 50),  -- #E6AE32 (Primary Gold)
        BrightGold     = Color3.fromRGB(255, 217, 120), -- #FFD978 (Polished Highlights)
        AntiqueGold    = Color3.fromRGB(184, 120, 24),  -- #B87818 (Engraved Recesses)
        DeepGoldShadow = Color3.fromRGB(96, 57, 14),    -- #60390E (Shadow Depth)
        SapphireBlue   = Color3.fromRGB(18, 85, 184),   -- #1255B8 (Central & Inset Gems)
        RoyalBlue      = Color3.fromRGB(35, 109, 224),  -- #236DE0 (Secondary Blue)
        ElectricCyan   = Color3.fromRGB(85, 223, 255),  -- #55DFFF (Inner Glow & Energy)
        IceBlue        = Color3.fromRGB(185, 245, 255)  -- #B9F5FF (Core Spark)
    },
    Dimensions = {
        HubRadius      = 0.90, -- 1.8 studs diameter
        InnerRadius    = 1.85, -- 3.7 studs diameter
        MiddleRadius   = 3.25, -- 6.5 studs diameter
        OuterRadius    = 5.15, -- 10.3 studs main ring (+0.85 blades = ~12 studs total)
        BladeCount     = 24,
        DiscDepth      = 0.44
    },
    FollowOffset = {
        -- Centered behind upper torso, ~2.6 studs away, extends beyond both shoulders
        R15 = CFrame.new(0, 1.35, 2.65),
        R6  = CFrame.new(0, 1.50, 2.65)
    },
    RotationSpeed = {
        Idle      = 32,  -- Deliberate, majestic rotation (deg/sec)
        Awakening = 145, -- Accelerated rotation
        FastSpin  = 420  -- Rapid powerful spin
    },
    Timings = {
        Summon      = 2.3,
        Awakening   = 2.6,
        EnergyPulse = 1.8,
        FastSpin    = 2.0,
        Dismiss     = 1.7
    }
}

-- ========================================================================= --
-- [MODULE 2] : SudarshanGeometry (R6/R15 + Symmetrical 3D Ring/Blade Tools)
-- ========================================================================= --
local SudarshanGeometry = {}

function SudarshanGeometry.GetBackReference(char)
    if not char then return nil, "R15" end
    local uTorso = char:FindFirstChild("UpperTorso")
    if uTorso then
        return uTorso, "R15"
    end
    local torso = char:FindFirstChild("Torso")
    if torso then
        return torso, "R6"
    end
    return char:FindFirstChild("HumanoidRootPart"), "R15"
end

function SudarshanGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
    local p = Instance.new("Part")
    p.Name = name
    p.Shape = shape or Enum.PartType.Block
    p.Size = size
    p.Color = color
    p.Material = mat or Enum.Material.Metal
    p.Reflectance = refl or 0.30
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
    w.Reflectance = refl or 0.35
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

-- Builds a True 3D Hollow Ring with Raised Gold Borders & Recessed Antique Center
function SudarshanGeometry.BuildOrnamentalRing(parent, axis, name, radius, width, depth, segs, mainCol, borderCol, storeGlow)
    local step = (2 * math.pi) / segs
    local chord = 2 * radius * math.sin(step * 0.5) + 0.03
    for i = 1, segs do
        local ang = (i - 1) * step
        local dir = CFrame.Angles(0, 0, ang)

        -- Main Metallic Ring Body
        local seg = SudarshanGeometry.MakePart(
            parent, name .. "_Seg" .. i, Enum.PartType.Block,
            Vector3.new(width, chord, depth),
            mainCol, Enum.Material.Metal, 0.32, 0
        )
        SudarshanGeometry.Weld(axis, seg, dir * CFrame.new(radius, 0, 0))

        -- Raised Outer & Inner Ornamental Rim Trim (Visible on Both Front & Back)
        local trim = SudarshanGeometry.MakePart(
            parent, name .. "_Trim" .. i, Enum.PartType.Block,
            Vector3.new(width * 0.32, chord * 0.96, depth + 0.06),
            borderCol, Enum.Material.Metal, 0.42, 0
        )
        SudarshanGeometry.Weld(axis, trim, dir * CFrame.new(radius + width * 0.32, 0, 0))
        if storeGlow then table.insert(storeGlow, trim) end
    end
end

-- ========================================================================= --
-- [MODULE 3] : SudarshanBuilder (All 5 Structural Layers + Rear Geometry)
-- ========================================================================= --
local SudarshanBuilder = {}

function SudarshanBuilder.BuildCompleteChakra(model, rootPart, animFolder)
    local Col = SudarshanConfig.Colors
    local Dim = SudarshanConfig.Dimensions
    local G = SudarshanGeometry

    -- Requested Model Hierarchy
    local fHub    = Instance.new("Folder", model); fHub.Name    = "CentralHub"
    local fInner  = Instance.new("Folder", model); fInner.Name  = "InnerRing"
    local fMiddle = Instance.new("Folder", model); fMiddle.Name = "MiddleRing"
    local fOuter  = Instance.new("Folder", model); fOuter.Name  = "OuterRing"
    local fRear   = Instance.new("Folder", model); fRear.Name   = "RearStructure"

    -- Main Spin Axis Motor6D
    local spinAxis = G.MakePart(model, "SpinAxis", Enum.PartType.Ball, Vector3.new(0.2, 0.2, 0.2), Col.RoyalGold, Enum.Material.Metal, 0, 1)
    local spinMotor = G.CreateMotor(animFolder, "ChakraSpinMotor", rootPart, spinAxis, CFrame.new(), CFrame.new())

    -- References for Sequential Illumination Animations
    local animRefs = {
        SpinAxis = spinAxis,
        SpinMotor = spinMotor,
        InnerEnergyChannels = {},
        RingGlowParts = { Inner = {}, Middle = {}, Outer = {} },
        BladeGlowEdges = {},
        SapphireCore = nil,
        HubGlowRing = nil
    }

    -- ===================================================================== --
    -- 1. CENTRAL DIVINE HUB (Diameter 1.8, Depth 0.5, Floral + Sapphire)
    -- ===================================================================== --
    local centerDisc = G.MakePart(fHub, "CenterDisc", Enum.PartType.Cylinder, Vector3.new(0.46, 1.80, 1.80), Col.RoyalGold, Enum.Material.Metal, 0.38)
    G.Weld(spinAxis, centerDisc, CFrame.Angles(0, math.rad(90), 0))

    local innerBorder = G.MakePart(fHub, "InnerBorder", Enum.PartType.Cylinder, Vector3.new(0.50, 1.48, 1.48), Col.AntiqueGold, Enum.Material.Foil, 0.25)
    G.Weld(spinAxis, innerBorder, CFrame.Angles(0, math.rad(90), 0))

    local gemBezel = G.MakePart(fHub, "GemBezel", Enum.PartType.Cylinder, Vector3.new(0.54, 1.05, 1.05), Col.BrightGold, Enum.Material.Metal, 0.45)
    G.Weld(spinAxis, gemBezel, CFrame.Angles(0, math.rad(90), 0))

    -- 12 Symmetrical Floral Lotus Engravings around Hub (Front & Back depth)
    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local petal = G.MakeWedge(fHub, "HubEngravings_" .. i, Vector3.new(0.52, 0.34, 0.16), Col.BrightGold, Enum.Material.Metal, 0.42)
        G.Weld(spinAxis, petal, CFrame.Angles(0, 0, ang) * CFrame.new(0, 0.68, 0) * CFrame.Angles(0, math.rad(90), 0))
    end

    -- Subtle Golden Halo Ring around Sapphire
    local hubHalo = G.MakePart(fHub, "HubEnergyHalo", Enum.PartType.Cylinder, Vector3.new(0.56, 0.86, 0.86), Col.ElectricCyan, Enum.Material.Neon, 0, 0.35)
    G.Weld(spinAxis, hubHalo, CFrame.Angles(0, math.rad(90), 0))
    animRefs.HubGlowRing = hubHalo

    -- Deep Sapphire Blue Central Gemstone (Front & Back Facets + Cyan Core)
    local sapphireFront = G.MakePart(fHub, "SapphireGem", Enum.PartType.Ball, Vector3.new(0.72, 0.72, 0.36), Col.SapphireBlue, Enum.Material.Glass, 0.65, 0.06)
    G.Weld(spinAxis, sapphireFront, CFrame.new(0, 0, 0.16))

    local sapphireRear = G.MakePart(fRear, "RearHub", Enum.PartType.Ball, Vector3.new(0.72, 0.72, 0.36), Col.SapphireBlue, Enum.Material.Glass, 0.65, 0.06)
    G.Weld(spinAxis, sapphireRear, CFrame.new(0, 0, -0.16))

    local sapphireCore = G.MakePart(fHub, "SapphireInnerGlow", Enum.PartType.Ball, Vector3.new(0.42, 0.42, 0.58), Col.ElectricCyan, Enum.Material.Neon, 0, 0.20)
    G.Weld(spinAxis, sapphireCore)
    animRefs.SapphireCore = sapphireCore

    -- ===================================================================== --
    -- 2. INNER SACRED RING (Diameter ~3.7 studs, Lotus Motifs & Sapphire Insets)
    -- ===================================================================== --
    G.BuildOrnamentalRing(fInner, spinAxis, "InnerGoldRing", Dim.InnerRadius, 0.38, 0.36, 24, Col.RoyalGold, Col.BrightGold, animRefs.RingGlowParts.Inner)

    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local dir = CFrame.Angles(0, 0, ang)

        -- Radial Spoke connecting Hub to Inner Ring + Thin Cyan Energy Groove
        local spoke = G.MakePart(fInner, "DecorativeLines_" .. i, Enum.PartType.Block, Vector3.new(0.14, 0.95, 0.32), Col.AntiqueGold, Enum.Material.Metal, 0.3)
        G.Weld(spinAxis, spoke, dir * CFrame.new(0, 1.35, 0))

        local groove = G.MakePart(fInner, "EnergyGroove_" .. i, Enum.PartType.Block, Vector3.new(0.045, 0.85, 0.36), Col.ElectricCyan, Enum.Material.Neon, 0, 0.55)
        G.Weld(spinAxis, groove, dir * CFrame.new(0, 1.35, 0))
        table.insert(animRefs.InnerEnergyChannels, groove)

        -- Symmetrical Petal Motif + Sapphire Blue Inset Accent
        local motif = G.MakeWedge(fInner, "LotusMotifs_" .. i, Vector3.new(0.38, 0.42, 0.22), Col.BrightGold, Enum.Material.Metal, 0.4)
        G.Weld(spinAxis, motif, dir * CFrame.new(0, Dim.InnerRadius + 0.24, 0) * CFrame.Angles(0, math.rad(90), 0))

        if i % 2 == 1 then
            local inset = G.MakePart(fInner, "InnerSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.18, 0.18, 0.40), Col.SapphireBlue, Enum.Material.Glass, 0.6)
            G.Weld(spinAxis, inset, dir * CFrame.new(0, Dim.InnerRadius, 0))
        end
    end

    -- ===================================================================== --
    -- 3. MIDDLE GEOMETRIC RING (Diameter ~6.5 studs, Sacred Indian Motifs)
    -- ===================================================================== --
    G.BuildOrnamentalRing(fMiddle, spinAxis, "GeometricRing", Dim.MiddleRadius, 0.46, 0.40, 32, Col.AntiqueGold, Col.RoyalGold, animRefs.RingGlowParts.Middle)

    for i = 1, 16 do
        local ang = math.rad((i - 1) * 22.5)
        local dir = CFrame.Angles(0, 0, ang)

        -- Repeating Symmetrical Triangular Sacred Geometry Lattice
        local strut = G.MakePart(fMiddle, "RepeatingMotifs_" .. i, Enum.PartType.Block, Vector3.new(0.12, 1.48, 0.34), Col.RoyalGold, Enum.Material.Metal, 0.35)
        G.Weld(spinAxis, strut, dir * CFrame.new(0, 2.55, 0) * CFrame.Angles(0, 0, math.rad((i % 2 == 0) and 22 or -22)))

        -- Alternating Raised Ornamental Diamond & Sapphire Gemstones
        local diamond = G.MakePart(fMiddle, "EngravedDetails_" .. i, Enum.PartType.Block, Vector3.new(0.28, 0.28, 0.44), Col.BrightGold, Enum.Material.Metal, 0.42)
        G.Weld(spinAxis, diamond, dir * CFrame.new(0, Dim.MiddleRadius, 0) * CFrame.Angles(0, 0, math.rad(45)))

        if i % 2 == 0 then
            local gem = G.MakePart(fMiddle, "Gemstones_" .. i, Enum.PartType.Ball, Vector3.new(0.22, 0.22, 0.48), Col.RoyalBlue, Enum.Material.Glass, 0.65)
            G.Weld(spinAxis, gem, dir * CFrame.new(0, Dim.MiddleRadius, 0))
        end
    end

    -- ===================================================================== --
    -- 4. OUTER DIVINE BLADE RING (Main Ring + 24 Clockwise-Curved 3D Blades)
    -- ===================================================================== --
    G.BuildOrnamentalRing(fOuter, spinAxis, "MainOuterRing", Dim.OuterRadius, 0.52, 0.44, 36, Col.RoyalGold, Col.BrightGold, animRefs.RingGlowParts.Outer)

    -- Reinforced Structural Support Bars between Middle & Outer Rings (Front & Rear)
    for i = 1, 12 do
        local ang = math.rad((i - 1) * 30)
        local dir = CFrame.Angles(0, 0, ang)
        local bar = G.MakePart(fRear, "SupportGeometry_" .. i, Enum.PartType.Block, Vector3.new(0.18, 1.85, 0.36), Col.DeepGoldShadow, Enum.Material.Metal, 0.25)
        G.Weld(spinAxis, bar, dir * CFrame.new(0, 4.20, 0))

        local cLine = G.MakePart(fOuter, "OuterRadialLine_" .. i, Enum.PartType.Block, Vector3.new(0.05, 1.65, 0.40), Col.ElectricCyan, Enum.Material.Neon, 0, 0.6)
        G.Weld(spinAxis, cLine, dir * CFrame.new(0, 4.20, 0))
        table.insert(animRefs.InnerEnergyChannels, cLine)
    end

    -- 24 PRIMARY RADIAL BLADE UNITS (Blade01 .. Blade24)
    local bCount = Dim.BladeCount
    for i = 1, bCount do
        local ang = math.rad((i - 1) * (360 / bCount))
        local dir = CFrame.Angles(0, 0, ang)
        -- Slightly curved clockwise (-14 deg rake) for authentic Sudarshan Chakra silhouette
        local bladeBase = dir * CFrame.new(0, Dim.OuterRadius + 0.56, 0) * CFrame.Angles(0, 0, math.rad(-14))

        local bModel = Instance.new("Model", fOuter)
        bModel.Name = string.format("Blade%02d", i)

        local bLen   = 0.88
        local bHalfW = 0.26
        local bThick = 0.24

        -- Left Metallic Bevel Half (Royal Gold)
        local bLeft = G.MakeWedge(bModel, "BladeBevelL", Vector3.new(bThick, bLen, bHalfW), Col.RoyalGold, Enum.Material.Metal, 0.40)
        G.Weld(spinAxis, bLeft, bladeBase * CFrame.new(-bHalfW * 0.5, 0, 0) * CFrame.Angles(0, math.rad(90), 0))

        -- Right Polished Cutting Edge Half (Bright Gold)
        local bRight = G.MakeWedge(bModel, "BladeEdgeR", Vector3.new(bThick, bLen, bHalfW), Col.BrightGold, Enum.Material.Metal, 0.48)
        G.Weld(spinAxis, bRight, bladeBase * CFrame.new(bHalfW * 0.5, 0, 0) * CFrame.Angles(0, math.rad(-90), 0))

        -- Raised Central Golden Spine Ridge (Visible on both Front & Back)
        local ridge = G.MakePart(bModel, "CentralRidge", Enum.PartType.Block, Vector3.new(0.08, 0.68, 0.30), Col.AntiqueGold, Enum.Material.Metal, 0.35)
        G.Weld(spinAxis, ridge, bladeBase * CFrame.new(0, -0.06, 0))

        -- Subtle Glowing Cutting Edge Strip (Illuminates during Awakening & Pulse)
        local glowEdge = G.MakePart(bModel, "EdgeGlow", Enum.PartType.Block, Vector3.new(0.04, 0.62, 0.26), Col.ElectricCyan, Enum.Material.Neon, 0, 0.72)
        G.Weld(spinAxis, glowEdge, bladeBase * CFrame.new(bHalfW * 0.42, 0.04, 0))
        table.insert(animRefs.BladeGlowEdges, glowEdge)

        -- Secondary Radial Detail between Blades (Raised Ridge + Tiny Sapphire Inset)
        local midAng = ang + math.rad(360 / (bCount * 2))
        local midDir = CFrame.Angles(0, 0, midAng)
        local secRidge = G.MakePart(fOuter, "BladeDetails_" .. i, Enum.PartType.Block, Vector3.new(0.10, 0.38, 0.48), Col.AntiqueGold, Enum.Material.Metal, 0.35)
        G.Weld(spinAxis, secRidge, midDir * CFrame.new(0, Dim.OuterRadius, 0))

        if i % 2 == 1 then
            local tinyGem = G.MakePart(fOuter, "OuterSapphire_" .. i, Enum.PartType.Ball, Vector3.new(0.14, 0.14, 0.50), Col.SapphireBlue, Enum.Material.Glass, 0.65)
            G.Weld(spinAxis, tinyGem, midDir * CFrame.new(0, Dim.OuterRadius, 0))
        end
    end

    -- ===================================================================== --
    -- 5. REAR STRUCTURE REINFORCEMENT RINGS (Finished Premium Back Side)
    -- ===================================================================== --
    local rearInnerRing = G.MakePart(fRear, "RearRings_Inner", Enum.PartType.Cylinder, Vector3.new(0.12, 2.2, 2.2), Col.DeepGoldShadow, Enum.Material.Metal, 0.25)
    G.Weld(spinAxis, rearInnerRing, CFrame.new(0, 0, -0.22) * CFrame.Angles(0, math.rad(90), 0))

    return animRefs
end

-- ========================================================================= --
-- [MODULE 4] : SudarshanEffects (Soft Golden Aura, Cyan Glow, Trails, Dust)
-- ========================================================================= --
local SudarshanEffects = {}

function SudarshanEffects.Attach(fxFolder, animRefs)
    local Col = SudarshanConfig.Colors
    local axis = animRefs.SpinAxis

    -- Controlled Divine Lights (Warm Golden Aura + Central Cyan Core)
    local goldLight = Instance.new("PointLight", axis)
    goldLight.Name = "GoldenAura"
    goldLight.Color = Col.BrightGold
    goldLight.Range = 14
    goldLight.Brightness = 1.35

    local cyanLight = Instance.new("PointLight", animRefs.SapphireCore)
    cyanLight.Name = "CyanGlow"
    cyanLight.Color = Col.ElectricCyan
    cyanLight.Range = 9
    cyanLight.Brightness = 1.15

    -- Tiny Floating Golden Particles & Occasional Blue Sparks
    local goldDust = Instance.new("ParticleEmitter", axis)
    goldDust.Name = "Particles"
    goldDust.Texture = "rbxassetid://243660364"
    goldDust.Color = ColorSequence.new(Col.BrightGold, Col.RoyalGold)
    goldDust.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.14), NumberSequenceKeypoint.new(1, 0) })
    goldDust.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.2), NumberSequenceKeypoint.new(1, 1) })
    goldDust.Rate = 10
    goldDust.Speed = NumberRange.new(0.8, 2.2)
    goldDust.Lifetime = NumberRange.new(0.8, 1.6)
    goldDust.SpreadAngle = Vector2.new(180, 180)
    goldDust.LightEmission = 0.85

    local cyanSparks = Instance.new("ParticleEmitter", animRefs.SapphireCore)
    cyanSparks.Name = "BlueSparks"
    cyanSparks.Texture = "rbxassetid://243660364"
    cyanSparks.Color = ColorSequence.new(Col.ElectricCyan, Col.IceBlue)
    cyanSparks.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.11), NumberSequenceKeypoint.new(1, 0) })
    cyanSparks.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })
    cyanSparks.Rate = 5
    cyanSparks.Speed = NumberRange.new(1.5, 3.5)
    cyanSparks.Lifetime = NumberRange.new(0.5, 1.0)
    cyanSparks.SpreadAngle = Vector2.new(180, 180)
    cyanSparks.LightEmission = 1

    -- 4 Circumferential Energy Trails (Activate during Fast Spin & Awakening)
    local trails = {}
    local rOut = SudarshanConfig.Dimensions.OuterRadius + 0.65
    for i = 1, 4 do
        local ang = math.rad((i - 1) * 90)
        local tNode = SudarshanGeometry.MakePart(fxFolder, "TrailNode_" .. i, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.ElectricCyan, Enum.Material.Neon, 0, 1)
        SudarshanGeometry.Weld(axis, tNode, CFrame.Angles(0, 0, ang) * CFrame.new(0, rOut, 0))
        local a0 = Instance.new("Attachment", tNode); a0.Position = Vector3.new(0, 0.25, 0)
        local a1 = Instance.new("Attachment", tNode); a1.Position = Vector3.new(0, -0.25, 0)
        local tr = Instance.new("Trail", fxFolder)
        tr.Name = "EnergyTrails_" .. i
        tr.Attachment0 = a0
        tr.Attachment1 = a1
        tr.Color = ColorSequence.new(Col.BrightGold, Col.ElectricCyan)
        tr.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.25), NumberSequenceKeypoint.new(1, 1) })
        tr.Lifetime = 0.35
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
    pe.Size = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.32), NumberSequenceKeypoint.new(1, 0) })
    pe.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.1), NumberSequenceKeypoint.new(1, 1) })
    pe.Rate = 0
    pe.Speed = NumberRange.new(4, 10)
    pe.Lifetime = NumberRange.new(0.4, 0.9)
    pe.SpreadAngle = Vector2.new(180, 180)
    pe.LightEmission = 1
    pe:Emit(count or 32)
    task.delay(1.0, function() if pe and pe.Parent then pe:Destroy() end end)
end

-- ========================================================================= --
-- [MODULE 5 & 6] : SudarshanAnimation & SudarshanController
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

    -- Requested Model Hierarchy: SudarshanChakra
    local model = Instance.new("Model", char)
    model.Name = "SudarshanChakra"

    local fRoot = Instance.new("Folder", model); fRoot.Name = "Root"
    local fFX   = Instance.new("Folder", model); fFX.Name   = "DivineEffects"
    local fAnim = Instance.new("Folder", model); fAnim.Name = "AnimationController"

    local rootPart = G.MakePart(fRoot, "RootPart", Enum.PartType.Ball, Vector3.new(0.25, 0.25, 0.25), Col.RoyalGold, Enum.Material.Metal, 0, 1)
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
        Mode = "Summon", -- Summon | IdleRotation | Awakening | EnergyPulse | FastSpin | Dismiss
        Angle = 0,
        Timer = 0,
        ModeElapsed = 0,
        PulseFired = false,
        Conn = nil
    }

    -- Summon Golden Light Burst
    SudarshanEffects.Burst(animRefs.SapphireCore, Col.BrightGold, 35)

    state.Conn = RunService.RenderStepped:Connect(function(dt)
        if not model or not model.Parent or not backRef or not backRef.Parent then
            if state.Conn then state.Conn:Disconnect() end
            return
        end

        state.Timer += dt
        state.ModeElapsed += dt

        -- Auto-Transitions back to IdleRotation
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

        -- 1. Rotation Speed & Subtle Levitation
        local rotSpeed = SudarshanConfig.RotationSpeed.Idle
        local hoverY = math.sin(t * 1.8) * 0.14
        local trailsOn = false
        local goldBright = 1.35 + math.sin(t * 2.2) * 0.25
        local cyanBright = 1.15 + math.sin(t * 3.0) * 0.30
        local channelTrans = 0.55
        local bladeGlowTrans = 0.72

        if state.Mode == "Summon" then
            local p = math.min(1, mt / SudarshanConfig.Timings.Summon)
            local ease = 1 - math.pow(1 - p, 3)
            rotSpeed = 160 * (1 - ease) + SudarshanConfig.RotationSpeed.Idle
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY - (1 - ease) * 0.8, (1 - ease) * 1.2)
            goldBright = 2.4 * math.sin(p * math.pi) + 1.35

        elseif state.Mode == "Awakening" then
            local p = math.min(1, mt / SudarshanConfig.Timings.Awakening)
            local curve = math.sin(p * math.pi)
            rotSpeed = SudarshanConfig.RotationSpeed.Idle + (SudarshanConfig.RotationSpeed.Awakening - SudarshanConfig.RotationSpeed.Idle) * curve
            trailsOn = curve > 0.35
            goldBright = 1.35 + curve * 1.8
            cyanBright = 1.15 + curve * 2.2
            channelTrans = 0.55 - curve * 0.50
            bladeGlowTrans = 0.72 - curve * 0.65

            if p > 0.25 and not state.PulseFired then
                state.PulseFired = true
                SudarshanEffects.Burst(animRefs.SapphireCore, Col.ElectricCyan, 35)
                SudarshanEffects.Burst(animRefs.SpinAxis, Col.BrightGold, 30)
            end
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)

        elseif state.Mode == "EnergyPulse" then
            local p = math.min(1, mt / SudarshanConfig.Timings.EnergyPulse)
            local curve = math.sin(p * math.pi)
            cyanBright = 1.15 + curve * 2.6
            channelTrans = 0.55 - curve * 0.52
            bladeGlowTrans = (p > 0.45) and (0.72 - curve * 0.68) or 0.72

            if not state.PulseFired then
                state.PulseFired = true
                SudarshanEffects.Burst(animRefs.SapphireCore, Col.ElectricCyan, 40)
                -- Expanding Cyan-Gold Energy Pulse Ring
                local wave = G.MakePart(fFX, "SacredPulseWave", Enum.PartType.Cylinder, Vector3.new(0.14, 2.0, 2.0), Col.ElectricCyan, Enum.Material.Neon, 0, 0.2)
                G.Weld(animRefs.SpinAxis, wave, CFrame.Angles(0, math.rad(90), 0))
                local tw = TweenService:Create(wave, TweenInfo.new(0.85, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
                    Size = Vector3.new(0.08, 16, 16),
                    Transparency = 1
                })
                tw:Play()
                tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
            end
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)

        elseif state.Mode == "FastSpin" then
            local p = math.min(1, mt / SudarshanConfig.Timings.FastSpin)
            local curve = math.sin(p * math.pi)
            rotSpeed = SudarshanConfig.RotationSpeed.Idle + (SudarshanConfig.RotationSpeed.FastSpin - SudarshanConfig.RotationSpeed.Idle) * curve
            trailsOn = true
            goldBright = 1.35 + curve * 1.4
            bladeGlowTrans = 0.72 - curve * 0.55
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)

        else
            state.BackMotor.C0 = state.BaseOffset * CFrame.new(0, hoverY, 0)
        end

        -- Apply Smooth Clockwise Central Axis Rotation
        state.Angle = (state.Angle - dt * rotSpeed) % 360
        animRefs.SpinMotor.C0 = CFrame.Angles(0, 0, math.rad(state.Angle))

        -- Update Energy Channels, Blade Edges, Lights & Trails
        if state.Mode ~= "Dismiss" then
            for _, ch in ipairs(animRefs.InnerEnergyChannels) do ch.Transparency = channelTrans end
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
    SudarshanEffects.Burst(st.Refs.SapphireCore, SudarshanConfig.Colors.BrightGold, 35)
    st.FX.GoldDust.Enabled = false
    st.FX.CyanSparks.Enabled = false
    for _, tr in ipairs(st.FX.Trails) do tr.Enabled = false end

    for _, desc in ipairs(st.Model:GetDescendants()) do
        if desc:IsA("BasePart") then
            TweenService:Create(desc, TweenInfo.new(1.3, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
        elseif desc:IsA("PointLight") then
            TweenService:Create(desc, TweenInfo.new(1.1), { Brightness = 0 }):Play()
        end
    end

    task.delay(1.5, function()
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
title.Text = "🔱 ZAYN • ANANT SUDARSHAN CHAKRA"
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
