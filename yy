-- ========================================================================= --
-- 🦋 PROJECT: ZAYN – VOID BUTTERFLY WINGS (ETERNAL ABYSS 3D EDITION)        --
-- Wingspan: ~17 Studs | 4 Articulated 3D Sections (Upper & Lower)           --
-- Palette: Abyss Black, Deep Violet, Royal Purple, Neon Violet, Pink, Cyan  --
-- Animations: Spawn (2.8s) | Idle | Fly | Special Spread (3s) | Despawn     --
-- ========================================================================= --

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local TweenService = game:GetService("TweenService")
local UserInputService = game:GetService("UserInputService")
local CoreGui = game:GetService("CoreGui")

local LocalPlayer = Players.LocalPlayer
local UI_PARENT = (gethui and gethui()) or CoreGui

-- Cleanup Old Test UI
local oldGui = UI_PARENT:FindFirstChild("ZaynVoidButterflyUI")
if oldGui then oldGui:Destroy() end

-- ========================================================================= --
-- [CONFIG] : VOID COSMIC COLOR PALETTE & DIMENSIONS
-- ========================================================================= --
local VoidButterflyConfig = {
    Colors = {
        AbyssBlack   = Color3.fromRGB(13, 7, 24),    -- 25% Outer borders & frame
        DeepViolet   = Color3.fromRGB(47, 16, 88),   -- 45% Main membrane base
        RoyalPurple  = Color3.fromRGB(103, 38, 177), -- 15% Internal patterns & veins
        NeonViolet   = Color3.fromRGB(165, 75, 255), -- 10% Major energy veins & edge glow
        MagicalPink  = Color3.fromRGB(238, 105, 220),-- 4%  Circular markings & lower edge highlights
        SoftCyan     = Color3.fromRGB(112, 205, 255) -- 1%  Tiny center highlights & rare sparks
    },
    Dimensions = {
        RootOffsetY  = 0.35,
        RootOffsetZ  = 0.58,
        RootWidth    = 1.0,
        RootHeight   = 1.4,
        BorderThick  = 0.15
    },
    Timings = {
        SpawnDuration   = 2.8,
        SpreadDuration  = 3.0,
        DespawnDuration = 2.5
    }
}

-- ========================================================================= --
-- [MODULE 1] : VoidButterflyGeometry (3D Primitives, Curved Frames & Veins)
-- ========================================================================= --
local VoidButterflyGeometry = {}

function VoidButterflyGeometry.MakePart(parent, name, shape, size, color, mat, refl, trans)
    local p = Instance.new("Part")
    p.Name = name
    p.Shape = shape or Enum.PartType.Block
    p.Size = size
    p.Color = color
    p.Material = mat or Enum.Material.SmoothPlastic
    p.Reflectance = refl or 0.1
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

function VoidButterflyGeometry.MakeWedge(parent, name, size, color, mat, refl, trans)
    local w = Instance.new("WedgePart")
    w.Name = name
    w.Size = size
    w.Color = color
    w.Material = mat or Enum.Material.SmoothPlastic
    w.Reflectance = refl or 0.1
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

function VoidButterflyGeometry.Weld(p0, p1, c0)
    p1.CFrame = p0.CFrame * (c0 or CFrame.new())
    local w = Instance.new("Weld")
    w.Part0 = p0
    w.Part1 = p1
    w.C0 = c0 or CFrame.new()
    w.Parent = p1
    return w
end

-- Connects a list of local 3D points into a smooth curved tubular frame or vein
function VoidButterflyGeometry.BuildCurvedTube(parent, rootPart, namePrefix, points, thickness, color, mat, trans, storeTable)
    for i = 1, #points - 1 do
        local a = points[i]
        local b = points[i + 1]
        local dist = (b - a).Magnitude
        if dist > 0.01 then
            local mid = (a + b) * 0.5
            local cf = CFrame.lookAt(mid, b)
            local seg = VoidButterflyGeometry.MakePart(
                parent, namePrefix .. "_" .. i, Enum.PartType.Block,
                Vector3.new(thickness, thickness, dist + thickness * 0.45),
                color, mat or Enum.Material.Metal, 0.25, trans or 0
            )
            VoidButterflyGeometry.Weld(rootPart, seg, cf)
            if storeTable then table.insert(storeTable, seg) end
        end
    end
end

-- ========================================================================= --
-- [MODULE 2] : VoidButterflyRig (R6 & R15 Upper Back Attachment + Motor6D)
-- ========================================================================= --
local VoidButterflyRig = {}

function VoidButterflyRig.GetUpperBack(char)
    if not char then return nil end
    return char:FindFirstChild("UpperTorso") or char:FindFirstChild("Torso")
end

function VoidButterflyRig.CreateMotor(parent, name, p0, p1, c0, c1)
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
-- [MODULE 3] : VoidButterflyBuilder (4 Wing Sections: Upper & Lower)
-- ========================================================================= --
local VoidButterflyBuilder = {}

-- Builds Upper Wing (Length ~4.8, Height ~5.5, Max Width ~4.2)
function VoidButterflyBuilder.BuildUpperWing(wingFolder, wingRoot, rigFolder, sideName, sign)
    local Col = VoidButterflyConfig.Colors
    local G = VoidButterflyGeometry

    local fFrame    = Instance.new("Folder", wingFolder); fFrame.Name    = "OuterFrame"
    local fMembrane = Instance.new("Folder", wingFolder); fMembrane.Name = "Membrane"
    local fMainVein = Instance.new("Folder", wingFolder); fMainVein.Name = "MainVeins"
    local fSecVein  = Instance.new("Folder", wingFolder); fSecVein.Name  = "SecondaryVeins"
    local fPatterns = Instance.new("Folder", wingFolder); fPatterns.Name = "DecorativePatterns"

    -- Articulated Upper Wing Pivot
    local pivot = G.MakePart(
        fFrame, sideName .. "Pivot", Enum.PartType.Ball,
        Vector3.new(0.45, 0.45, 0.35), Col.AbyssBlack, Enum.Material.Metal, 0.25, 0
    )
    local baseC0 = CFrame.new(sign * 0.45, 0.28, 0.08)
    local motor = VoidButterflyRig.CreateMotor(rigFolder, sideName .. "Motor", wingRoot, pivot, baseC0, CFrame.new())

    -- A. CURVED OUTER WING FRAME (Abyss Black, 0.15 studs thick, broad butterfly arc)
    local outlinePts = {
        Vector3.new(0, 0, 0),
        Vector3.new(sign * 1.4, 1.3, 0.12),
        Vector3.new(sign * 3.1, 2.5, 0.26),
        Vector3.new(sign * 5.0, 3.3, 0.36),
        Vector3.new(sign * 6.8, 3.6, 0.42), -- Outer pointed tip
        Vector3.new(sign * 7.6, 3.1, 0.46),
        Vector3.new(sign * 7.2, 1.8, 0.40), -- Rounded outer edge
        Vector3.new(sign * 6.0, 0.5, 0.30),
        Vector3.new(sign * 4.4, -0.4, 0.20),
        Vector3.new(sign * 2.2, -0.5, 0.10),
        Vector3.new(0, -0.2, 0)
    }
    G.BuildCurvedTube(fFrame, pivot, "UpperFrame", outlinePts, VoidButterflyConfig.Dimensions.BorderThick, Col.AbyssBlack, Enum.Material.Metal, 0)

    -- B. TRANSLUCENT MEMBRANE (Layered Deep Violet & Royal Purple Panels with 3D Curve)
    local memPanels = {
        { pos = Vector3.new(sign * 1.9, 0.8, 0.10),  sz = Vector3.new(3.2, 2.2, 0.06), ang = Vector3.new(-4, sign * -6, sign * 24), col = Col.DeepViolet,  tr = 0.24 },
        { pos = Vector3.new(sign * 4.2, 1.6, 0.24),  sz = Vector3.new(3.8, 2.8, 0.06), ang = Vector3.new(-6, sign * -8, sign * 18), col = Col.DeepViolet,  tr = 0.28 },
        { pos = Vector3.new(sign * 6.0, 2.3, 0.36),  sz = Vector3.new(2.6, 2.2, 0.05), ang = Vector3.new(-6, sign * -10, sign * 10), col = Col.RoyalPurple, tr = 0.32 },
        { pos = Vector3.new(sign * 5.2, 0.6, 0.28),  sz = Vector3.new(2.8, 1.6, 0.05), ang = Vector3.new(-4, sign * -8, sign * -8),  col = Col.DeepViolet,  tr = 0.30 }
    }
    for i, mp in ipairs(memPanels) do
        local p = G.MakePart(fMembrane, "UpperMembrane_" .. i, Enum.PartType.Block, mp.sz, mp.col, Enum.Material.Glass, 0.2, mp.tr)
        G.Weld(pivot, p, CFrame.new(mp.pos) * CFrame.Angles(math.rad(mp.ang.X), math.rad(mp.ang.Y), math.rad(mp.ang.Z)))
    end

    -- C. INTERNAL VEIN STRUCTURE (6 Major Veins + 6 Branching Secondary Veins = 12 Veins)
    local veinParts = {}
    local mainVeinPaths = {
        { Vector3.new(0, 0, 0.04), Vector3.new(sign * 2.4, 1.5, 0.18), Vector3.new(sign * 5.2, 2.8, 0.34), Vector3.new(sign * 7.2, 3.2, 0.44) },
        { Vector3.new(0, 0, 0.04), Vector3.new(sign * 2.6, 1.0, 0.18), Vector3.new(sign * 5.4, 1.9, 0.34), Vector3.new(sign * 7.1, 2.2, 0.42) },
        { Vector3.new(0, 0, 0.04), Vector3.new(sign * 2.4, 0.5, 0.16), Vector3.new(sign * 4.8, 1.0, 0.28), Vector3.new(sign * 6.6, 1.2, 0.36) },
        { Vector3.new(0, 0, 0.04), Vector3.new(sign * 2.0, 0.1, 0.14), Vector3.new(sign * 4.2, 0.2, 0.24), Vector3.new(sign * 5.8, 0.3, 0.30) },
        { Vector3.new(0, -0.1, 0.04), Vector3.new(sign * 1.8, -0.2, 0.12), Vector3.new(sign * 3.8, -0.3, 0.20) },
        { Vector3.new(0, 0.1, 0.04), Vector3.new(sign * 1.8, 1.4, 0.16), Vector3.new(sign * 3.8, 2.6, 0.30) }
    }
    for i, path in ipairs(mainVeinPaths) do
        local col = (i <= 3) and Col.NeonViolet or Col.RoyalPurple
        G.BuildCurvedTube(fMainVein, pivot, "MainVein_" .. i, path, 0.09, col, Enum.Material.Neon, 0.15, veinParts)
    end

    -- Secondary Branching Veins (0.045 studs)
    local secVeinPaths = {
        { Vector3.new(sign * 2.4, 1.5, 0.18), Vector3.new(sign * 3.8, 2.3, 0.28) },
        { Vector3.new(sign * 2.6, 1.0, 0.18), Vector3.new(sign * 4.4, 1.6, 0.28) },
        { Vector3.new(sign * 4.8, 1.0, 0.28), Vector3.new(sign * 6.0, 1.6, 0.36) },
        { Vector3.new(sign * 4.2, 0.2, 0.24), Vector3.new(sign * 5.2, -0.1, 0.28) },
        { Vector3.new(sign * 5.2, 2.8, 0.34), Vector3.new(sign * 6.4, 3.4, 0.40) },
        { Vector3.new(sign * 2.0, 0.1, 0.14), Vector3.new(sign * 3.2, -0.3, 0.18) }
    }
    for i, path in ipairs(secVeinPaths) do
        G.BuildCurvedTube(fSecVein, pivot, "SecVein_" .. i, path, 0.045, Col.NeonViolet, Enum.Material.Neon, 0.25, veinParts)
    end

    -- D. UPPER WING DECORATIVE PATTERNS (Central Oval + 2 Eye-Shaped Markings + Cyan/Pink Highlights)
    local patternParts = {}
    -- Central Oval Pattern
    local ovalOuter = G.MakePart(fPatterns, "CentralOvalBorder", Enum.PartType.Cylinder, Vector3.new(0.08, 1.55, 1.05), Col.NeonViolet, Enum.Material.Neon, 0, 0.15)
    G.Weld(pivot, ovalOuter, CFrame.new(sign * 3.4, 1.25, 0.20) * CFrame.Angles(0, math.rad(90), math.rad(sign * 18)))
    local ovalInner = G.MakePart(fPatterns, "CentralOvalCore", Enum.PartType.Cylinder, Vector3.new(0.09, 1.25, 0.78), Col.AbyssBlack, Enum.Material.SmoothPlastic, 0.1, 0.1)
    G.Weld(pivot, ovalInner, CFrame.new(sign * 3.4, 1.25, 0.20) * CFrame.Angles(0, math.rad(90), math.rad(sign * 18)))
    local cyanSpark = G.MakePart(fPatterns, "CenterCyanSpark", Enum.PartType.Ball, Vector3.new(0.24, 0.24, 0.12), Col.SoftCyan, Enum.Material.Neon, 0, 0.1)
    G.Weld(pivot, cyanSpark, CFrame.new(sign * 3.4, 1.25, 0.22))
    table.insert(patternParts, ovalOuter); table.insert(patternParts, cyanSpark)

    -- Two Elegant Eye-Shaped Butterfly Markings near Outer Edges
    local eyeCoords = {
        { pos = Vector3.new(sign * 6.0, 2.65, 0.39), sz = 0.85 },
        { pos = Vector3.new(sign * 5.7, 1.15, 0.33), sz = 0.68 }
    }
    for idx, ec in ipairs(eyeCoords) do
        local ring = G.MakePart(fPatterns, "EyeRing_" .. idx, Enum.PartType.Cylinder, Vector3.new(0.08, ec.sz, ec.sz), Col.NeonViolet, Enum.Material.Neon, 0, 0.1)
        G.Weld(pivot, ring, CFrame.new(ec.pos) * CFrame.Angles(0, math.rad(90), 0))
        local pinkDot = G.MakePart(fPatterns, "EyePinkCore_" .. idx, Enum.PartType.Ball, Vector3.new(ec.sz * 0.48, ec.sz * 0.48, 0.11), Col.MagicalPink, Enum.Material.Neon, 0, 0.05)
        G.Weld(pivot, pinkDot, CFrame.new(ec.pos))
        table.insert(patternParts, ring); table.insert(patternParts, pinkDot)
    end

    -- Edge Attachments for Violet Edge Glow & Dust
    local edgeAtts = {}
    for _, ptIdx in ipairs({4, 5, 7, 8}) do
        local aNode = G.MakePart(fFrame, "EdgeAttNode_" .. ptIdx, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.NeonViolet, Enum.Material.Neon, 0, 1)
        G.Weld(pivot, aNode, CFrame.new(outlinePts[ptIdx]))
        table.insert(edgeAtts, Instance.new("Attachment", aNode))
    end

    return {
        Motor = motor,
        BaseC0 = baseC0,
        Pivot = pivot,
        Veins = veinParts,
        Patterns = patternParts,
        EdgeAtts = edgeAtts
    }
end

-- Builds Lower Wing (Length ~3.8, Height ~3.5, 2 Curved Swallowtail Extensions, 3 Circular Markings)
function VoidButterflyBuilder.BuildLowerWing(wingFolder, wingRoot, rigFolder, sideName, sign)
    local Col = VoidButterflyConfig.Colors
    local G = VoidButterflyGeometry

    local fFrame    = Instance.new("Folder", wingFolder); fFrame.Name    = "OuterFrame"
    local fMembrane = Instance.new("Folder", wingFolder); fMembrane.Name = "Membrane"
    local fMainVein = Instance.new("Folder", wingFolder); fMainVein.Name = "MainVeins"
    local fPatterns = Instance.new("Folder", wingFolder); fPatterns.Name = "DecorativePatterns"

    local pivot = G.MakePart(
        fFrame, sideName .. "Pivot", Enum.PartType.Ball,
        Vector3.new(0.38, 0.38, 0.30), Col.AbyssBlack, Enum.Material.Metal, 0.25, 0
    )
    local baseC0 = CFrame.new(sign * 0.36, -0.32, 0.12)
    local motor = VoidButterflyRig.CreateMotor(rigFolder, sideName .. "Motor", wingRoot, pivot, baseC0, CFrame.new())

    -- A. CURVED LOWER OUTER FRAME + 2 SUBTLE POINTED EXTENSIONS
    local lowerPts = {
        Vector3.new(0, 0, 0),
        Vector3.new(sign * 1.6, -0.2, 0.10),
        Vector3.new(sign * 3.4, -0.7, 0.22),
        Vector3.new(sign * 4.5, -1.7, 0.30),
        Vector3.new(sign * 4.2, -2.9, 0.32), -- Outer pointed extension 1
        Vector3.new(sign * 3.1, -3.5, 0.26), -- Outer pointed extension 2
        Vector3.new(sign * 1.8, -3.1, 0.18),
        Vector3.new(sign * 0.7, -2.0, 0.08),
        Vector3.new(0, -0.6, 0)
    }
    G.BuildCurvedTube(fFrame, pivot, "LowerFrame", lowerPts, 0.13, Col.AbyssBlack, Enum.Material.Metal, 0)

    -- Two Curved Decorative Pointed Tail Extensions
    local ext1 = G.MakeWedge(fFrame, "TailExtension_1", Vector3.new(0.10, 1.05, 0.24), Col.AbyssBlack, Enum.Material.Metal, 0.25, 0)
    G.Weld(pivot, ext1, CFrame.new(sign * 4.35, -3.35, 0.34) * CFrame.Angles(math.rad(-8), math.rad(sign * 90), math.rad(sign * -165)))
    local ext2 = G.MakeWedge(fFrame, "TailExtension_2", Vector3.new(0.09, 0.90, 0.20), Col.DeepViolet, Enum.Material.Metal, 0.25, 0)
    G.Weld(pivot, ext2, CFrame.new(sign * 3.05, -3.95, 0.28) * CFrame.Angles(math.rad(-8), math.rad(sign * 90), math.rad(sign * 170)))

    -- B. DARKER TRANSLUCENT MEMBRANE
    local m1 = G.MakePart(fMembrane, "LowerMembrane_1", Enum.PartType.Block, Vector3.new(3.2, 2.3, 0.05), Col.DeepViolet, Enum.Material.Glass, 0.18, 0.26)
    G.Weld(pivot, m1, CFrame.new(sign * 2.1, -1.5, 0.15) * CFrame.Angles(math.rad(-4), math.rad(sign * -6), math.rad(sign * -24)))
    local m2 = G.MakePart(fMembrane, "LowerMembrane_2", Enum.PartType.Block, Vector3.new(2.2, 1.8, 0.05), Col.AbyssBlack, Enum.Material.Glass, 0.15, 0.30)
    G.Weld(pivot, m2, CFrame.new(sign * 3.1, -2.4, 0.24) * CFrame.Angles(math.rad(-6), math.rad(sign * -8), math.rad(sign * -35)))

    -- C. INTERNAL LOWER VEINS (5 Veins)
    local veinParts = {}
    local lVeins = {
        { Vector3.new(0, -0.1, 0.04), Vector3.new(sign * 2.0, -0.7, 0.16), Vector3.new(sign * 4.1, -1.7, 0.28) },
        { Vector3.new(0, -0.2, 0.04), Vector3.new(sign * 1.9, -1.3, 0.16), Vector3.new(sign * 3.8, -2.6, 0.28) },
        { Vector3.new(0, -0.3, 0.04), Vector3.new(sign * 1.5, -1.8, 0.14), Vector3.new(sign * 2.9, -3.2, 0.24) },
        { Vector3.new(0, -0.4, 0.04), Vector3.new(sign * 1.0, -1.9, 0.10), Vector3.new(sign * 1.7, -2.8, 0.16) },
        { Vector3.new(sign * 1.9, -1.3, 0.16), Vector3.new(sign * 2.9, -2.2, 0.22) }
    }
    for i, path in ipairs(lVeins) do
        G.BuildCurvedTube(fMainVein, pivot, "LowerVein_" .. i, path, 0.065, Col.RoyalPurple, Enum.Material.Neon, 0.2, veinParts)
    end

    -- D. THREE CIRCULAR DECORATIVE MARKINGS + SUBTLE GLOWING PINK EDGE
    local patternParts = {}
    local marks = {
        Vector3.new(sign * 3.5, -1.8, 0.26),
        Vector3.new(sign * 2.9, -2.7, 0.24),
        Vector3.new(sign * 1.9, -2.5, 0.18)
    }
    for idx, pos in ipairs(marks) do
        local m = G.MakePart(fPatterns, "LowerMark_" .. idx, Enum.PartType.Ball, Vector3.new(0.36, 0.36, 0.10), Col.MagicalPink, Enum.Material.Neon, 0, 0.15)
        G.Weld(pivot, m, CFrame.new(pos))
        table.insert(patternParts, m)
    end

    -- Lower Edge Attachments for Falling Butterfly Particles
    local lowerAtts = {}
    for _, ptIdx in ipairs({4, 5, 6}) do
        local aNode = G.MakePart(fFrame, "LowerEdgeAtt_" .. ptIdx, Enum.PartType.Ball, Vector3.new(0.1, 0.1, 0.1), Col.MagicalPink, Enum.Material.Neon, 0, 1)
        G.Weld(pivot, aNode, CFrame.new(lowerPts[ptIdx]))
        table.insert(lowerAtts, Instance.new("Attachment", aNode))
    end

    return {
        Motor = motor,
        BaseC0 = baseC0,
        Pivot = pivot,
        Veins = veinParts,
        Patterns = patternParts,
        LowerAtts = lowerAtts
    }
end

-- ========================================================================= --
-- [MODULE 4] : VoidButterflyEffects (Beams, Dust, Falling Butterflies, Lights)
-- ========================================================================= --
local VoidButterflyEffects = {}

function VoidButterflyEffects.Build(model, wingRoot, lUp, lLow, rUp, rLow)
    local Col = VoidButterflyConfig.Colors

    local fLights = Instance.new("Folder", model); fLights.Name = "VioletLighting"
    local fDust   = Instance.new("Folder", model); fDust.Name   = "MagicalParticles"
    local fBfly   = Instance.new("Folder", model); fBfly.Name   = "ButterflyParticles"

    local beams, dustEmitters, bflyEmitters, trails, lights = {}, {}, {}, {}, {}

    -- A. Violet Edge Glow Beams along Upper Outer Edges
    for idx, rig in ipairs({lUp, rUp}) do
        for i = 1, #rig.EdgeAtts - 1 do
            local b = Instance.new("Beam", fDust)
            b.Name = (idx == 1 and "Left" or "Right") .. "_VioletEdge_" .. i
            b.Attachment0 = rig.EdgeAtts[i]
            b.Attachment1 = rig.EdgeAtts[i + 1]
            b.Color = ColorSequence.new(Col.NeonViolet, Col.MagicalPink)
            b.Width0 = 0.08; b.Width1 = 0.08
            b.CurveSize0 = 0.3; b.CurveSize1 = -0.3
            b.LightEmission = 1
            b.Transparency = NumberSequence.new(0.25)
            table.insert(beams, b)
        end
    end

    -- B. Floating Magical Dust (Purple & Pink, low emission, slow upward drift)
    for _, rig in ipairs({lUp, rUp}) do
        for i = 1, #rig.EdgeAtts, 2 do
            local pe = Instance.new("ParticleEmitter", rig.EdgeAtts[i])
            pe.Name = "MagicalVoidDust"
            pe.Texture = "rbxassetid://243660364"
            pe.Color = ColorSequence.new(Col.NeonViolet, Col.MagicalPink)
            pe.Size = NumberSequence.new({
                NumberSequenceKeypoint.new(0, 0.12),
                NumberSequenceKeypoint.new(1, 0)
            })
            pe.Transparency = NumberSequence.new({
                NumberSequenceKeypoint.new(0, 0.2),
                NumberSequenceKeypoint.new(1, 1)
            })
            pe.Rate = 4
            pe.Speed = NumberRange.new(0.3, 0.9)
            pe.Lifetime = NumberRange.new(1.4, 2.4)
            pe.Acceleration = Vector3.new(0, 0.45, 0)
            pe.SpreadAngle = Vector2.new(55, 55)
            pe.LightEmission = 0.9
            table.insert(dustEmitters, pe)
        end
    end

    -- C. Falling Butterfly Particles from Lower Outer Edges
    for _, rig in ipairs({lLow, rLow}) do
        local pe = Instance.new("ParticleEmitter", rig.LowerAtts[2])
        pe.Name = "FallingButterflyParticles"
        pe.Texture = "rbxassetid://243660364"
        pe.Color = ColorSequence.new(Col.MagicalPink, Col.NeonViolet)
        pe.Size = NumberSequence.new({
            NumberSequenceKeypoint.new(0, 0.18),
            NumberSequenceKeypoint.new(0.6, 0.15),
            NumberSequenceKeypoint.new(1, 0)
        })
        pe.Transparency = NumberSequence.new({
            NumberSequenceKeypoint.new(0, 0.15),
            NumberSequenceKeypoint.new(1, 1)
        })
        pe.Rate = 2.5
        pe.Speed = NumberRange.new(0.4, 1.0)
        pe.Lifetime = NumberRange.new(1.8, 3.0)
        pe.Acceleration = Vector3.new(0, -0.45, 0)
        pe.RotSpeed = NumberRange.new(-45, 45)
        pe.SpreadAngle = Vector2.new(45, 45)
        pe.LightEmission = 1
        table.insert(bflyEmitters, pe)
    end

    -- D. Void Trail (Short Purple-Pink Trail during Flying / Special Spread)
    for idx, rig in ipairs({lUp, rUp}) do
        if #rig.EdgeAtts >= 3 then
            local tr = Instance.new("Trail", fDust)
            tr.Name = (idx == 1 and "Left" or "Right") .. "_VoidTrail"
            tr.Attachment0 = rig.EdgeAtts[1]
            tr.Attachment1 = rig.EdgeAtts[3]
            tr.Color = ColorSequence.new(Col.NeonViolet, Col.MagicalPink)
            tr.Transparency = NumberSequence.new({
                NumberSequenceKeypoint.new(0, 0.35),
                NumberSequenceKeypoint.new(1, 1)
            })
            tr.Lifetime = 0.32
            tr.LightEmission = 0.85
            tr.Enabled = false
            table.insert(trails, tr)
        end
    end

    -- E. Soft Magical Lighting (Left Violet, Right Purple, Lower Pink, Root Purple)
    local lLight = Instance.new("PointLight", lUp.Pivot)
    lLight.Name = "LeftVioletLight"; lLight.Color = Col.NeonViolet; lLight.Range = 12; lLight.Brightness = 1.15
    local rLight = Instance.new("PointLight", rUp.Pivot)
    rLight.Name = "RightPurpleLight"; rLight.Color = Col.RoyalPurple; rLight.Range = 12; rLight.Brightness = 1.15
    local pLight = Instance.new("PointLight", lLow.Pivot)
    pLight.Name = "LowerPinkLight"; pLight.Color = Col.MagicalPink; pLight.Range = 8; pLight.Brightness = 0.7
    local rootLight = Instance.new("PointLight", wingRoot)
    rootLight.Name = "RootPurpleLight"; rootLight.Color = Col.RoyalPurple; rootLight.Range = 9; rootLight.Brightness = 0.85
    lights = { lLight, rLight, pLight, rootLight }

    return {
        Beams = beams,
        Dust = dustEmitters,
        Butterflies = bflyEmitters,
        Trails = trails,
        Lights = lights
    }
end

-- ========================================================================= --
-- [MODULE 5 & 6] : VoidButterflyAnimation & VoidButterflyController
-- ========================================================================= --
local VoidButterflyController = {
    Active = nil
}

function VoidButterflyController.Equip(char)
    if VoidButterflyController.Active then
        VoidButterflyController.Unequip(true)
    end

    local backLimb = VoidButterflyRig.GetUpperBack(char)
    if not backLimb then return end

    -- Exact Requested Model Hierarchy: VoidButterflyWings
    local model = Instance.new("Model", char)
    model.Name = "VoidButterflyWings"

    local wingRoot = VoidButterflyGeometry.MakePart(
        model, "WingRoot", Enum.PartType.Block,
        Vector3.new(VoidButterflyConfig.Dimensions.RootWidth, VoidButterflyConfig.Dimensions.RootHeight, 0.25),
        VoidButterflyConfig.Colors.AbyssBlack, Enum.Material.Metal, 0.2, 1
    )
    VoidButterflyGeometry.Weld(
        backLimb, wingRoot,
        CFrame.new(0, VoidButterflyConfig.Dimensions.RootOffsetY, VoidButterflyConfig.Dimensions.RootOffsetZ)
    )

    local fLU  = Instance.new("Folder", model); fLU.Name  = "LeftUpperWing"
    local fLL  = Instance.new("Folder", model); fLL.Name  = "LeftLowerWing"
    local fRU  = Instance.new("Folder", model); fRU.Name  = "RightUpperWing"
    local fRL  = Instance.new("Folder", model); fRL.Name  = "RightLowerWing"
    local fRig = Instance.new("Folder", model); fRig.Name = "WingRig"

    local lUp  = VoidButterflyBuilder.BuildUpperWing(fLU, wingRoot, fRig, "LeftUpperWing",  -1)
    local lLow = VoidButterflyBuilder.BuildLowerWing(fLL, wingRoot, fRig, "LeftLowerWing",  -1)
    local rUp  = VoidButterflyBuilder.BuildUpperWing(fRU, wingRoot, fRig, "RightUpperWing",  1)
    local rLow = VoidButterflyBuilder.BuildLowerWing(fRL, wingRoot, fRig, "RightLowerWing",  1)

    local fx = VoidButterflyEffects.Build(model, wingRoot, lUp, lLow, rUp, rLow)

    local allVeins = {}
    for _, rig in ipairs({lUp, lLow, rUp, rLow}) do
        for _, v in ipairs(rig.Veins) do table.insert(allVeins, v) end
    end

    local state = {
        Model = model,
        WingRoot = wingRoot,
        LUp = lUp, LLow = lLow, RUp = rUp, RLow = rLow,
        FX = fx,
        Veins = allVeins,
        Mode = "Spawn", -- Spawn | Idle | Flying | SpecialSpread | Despawn
        Timer = 0,
        ModeElapsed = 0,
        WaveFired = false,
        Conn = nil
    }

    -- Spawn Burst
    for _, pe in ipairs(fx.Dust) do pe:Emit(8) end

    state.Conn = RunService.RenderStepped:Connect(function(dt)
        if not model or not model.Parent or not backLimb or not backLimb.Parent then
            if state.Conn then state.Conn:Disconnect() end
            return
        end

        state.Timer += dt
        state.ModeElapsed += dt

        local upYaw, lowYaw, upPitch = 16, 20, 0
        local lightMult = 1.0
        local trailOn = false

        if state.Mode == "Spawn" then
            -- 2.8s Sequential Unfold: Upper wings first -> Lower wings follow
            local p = math.min(1, state.ModeElapsed / VoidButterflyConfig.Timings.SpawnDuration)
            local upEase  = 1 - math.pow(1 - math.min(1, p * 1.25), 3)
            local lowEase = 1 - math.pow(1 - math.max(0, (p - 0.25) / 0.75), 3)
            upYaw  = 82 - upEase * 66
            lowYaw = 84 - lowEase * 64
            lightMult = 0.4 + p * 0.8
            if p >= 1 then
                state.Mode = "Idle"
                state.ModeElapsed = 0
                for _, pe in ipairs(fx.Butterflies) do pe:Emit(6) end
            end

        elseif state.Mode == "Idle" then
            -- Elegant, mysterious, slow supernatural sway (NOT constant flapping)
            local sway = math.sin(state.Timer * 1.35)
            local swayDelay = math.sin(state.Timer * 1.35 - 0.55)
            upYaw  = 16 + sway * 5.0
            lowYaw = 20 + swayDelay * 4.2
            upPitch = sway * 1.8

        elseif state.Mode == "Flying" then
            -- Graceful giant butterfly wingbeats with delayed lower-wing follow-through
            local beat = math.sin(state.Timer * 3.6)
            local beatDelay = math.sin(state.Timer * 3.6 - 0.65)
            upYaw  = 24 + beat * 38
            lowYaw = 26 + beatDelay * 32
            upPitch = beat * 6
            trailOn = true

        elseif state.Mode == "SpecialSpread" then
            -- 3.0s Fold inward -> Veins glow -> Dramatic Spread + Soft Purple Energy Wave
            local t = state.ModeElapsed
            trailOn = true
            if t < 0.85 then
                local p = t / 0.85
                upYaw  = 16 + p * 56
                lowYaw = 20 + p * 52
                lightMult = 1.0 + p * 1.1
            elseif t < 1.80 then
                local p = (t - 0.85) / 0.95
                local snap = 1 - math.pow(1 - p, 4)
                upYaw  = 72 - snap * 80 -- Wide open to -8 deg
                lowYaw = 72 - snap * 76
                lightMult = 2.4 - p * 0.5

                if not state.WaveFired then
                    state.WaveFired = true
                    for _, pe in ipairs(fx.Butterflies) do pe:Emit(16) end
                    for _, pe in ipairs(fx.Dust) do pe:Emit(14) end

                    -- Soft Purple Energy Wave behind wings
                    local wave = VoidButterflyGeometry.MakePart(
                        model, "VoidEnergyWave", Enum.PartType.Cylinder,
                        Vector3.new(0.16, 2.2, 2.2),
                        VoidButterflyConfig.Colors.NeonViolet, Enum.Material.Neon, 0, 0.2
                    )
                    VoidButterflyGeometry.Weld(wingRoot, wave, CFrame.new(0, 0, 0.55) * CFrame.Angles(0, math.rad(90), 0))
                    local tw = TweenService:Create(wave, TweenInfo.new(1.0, Enum.EasingStyle.Quart, Enum.EasingDirection.Out), {
                        Size = Vector3.new(0.10, 22, 22),
                        Transparency = 1
                    })
                    tw:Play()
                    tw.Completed:Connect(function() if wave and wave.Parent then wave:Destroy() end end)
                end
            elseif t < VoidButterflyConfig.Timings.SpreadDuration then
                local p = (t - 1.80) / (VoidButterflyConfig.Timings.SpreadDuration - 1.80)
                upYaw  = -8 + p * 24
                lowYaw = -4 + p * 24
                lightMult = 1.9 - p * 0.9
            else
                state.Mode = "Idle"
                state.ModeElapsed = 0
                state.WaveFired = false
            end

        elseif state.Mode == "Despawn" then
            local p = math.min(1, state.ModeElapsed / VoidButterflyConfig.Timings.DespawnDuration)
            upYaw  = 16 + p * 74
            lowYaw = 20 + p * 70
            lightMult = math.max(0, 1 - p)
        end

        -- Apply Symmetric Articulated Motor6D Transforms
        state.LUp.Motor.C0  = state.LUp.BaseC0  * CFrame.Angles(math.rad(upPitch), math.rad(upYaw), 0)
        state.RUp.Motor.C0  = state.RUp.BaseC0  * CFrame.Angles(math.rad(upPitch), math.rad(-upYaw), 0)
        state.LLow.Motor.C0 = state.LLow.BaseC0 * CFrame.Angles(math.rad(upPitch * 0.6), math.rad(lowYaw), 0)
        state.RLow.Motor.C0 = state.RLow.BaseC0 * CFrame.Angles(math.rad(upPitch * 0.6), math.rad(-lowYaw), 0)

        -- Subtle Energy Vein Pulse (Root -> Tips)
        local veinPulse = 0.15 + (math.sin(state.Timer * 2.8) * 0.5 + 0.5) * 0.3
        for _, v in ipairs(state.Veins) do
            if state.Mode ~= "Despawn" then
                v.Transparency = (state.Mode == "SpecialSpread") and 0.02 or veinPulse
            end
        end

        for _, tr in ipairs(fx.Trails) do tr.Enabled = trailOn end
        if fx.Lights[1] then fx.Lights[1].Brightness = 1.15 * lightMult end
        if fx.Lights[2] then fx.Lights[2].Brightness = 1.15 * lightMult end
        if fx.Lights[3] then fx.Lights[3].Brightness = 0.70 * lightMult end
        if fx.Lights[4] then fx.Lights[4].Brightness = 0.85 * lightMult end
    end)

    VoidButterflyController.Active = state
end

function VoidButterflyController.SetMode(newMode)
    if not VoidButterflyController.Active then return end
    VoidButterflyController.Active.Mode = newMode
    VoidButterflyController.Active.ModeElapsed = 0
    VoidButterflyController.Active.WaveFired = false
end

function VoidButterflyController.Unequip(instant)
    local st = VoidButterflyController.Active
    if not st then return end
    VoidButterflyController.Active = nil

    if instant or not st.Model or not st.Model.Parent then
        if st.Conn then st.Conn:Disconnect() end
        if st.Model then st.Model:Destroy() end
        return
    end

    -- 2.5s Smooth Despawn: Dim veins -> Fold inward -> Drift butterflies -> Cleanup
    st.Mode = "Despawn"
    st.ModeElapsed = 0
    for _, pe in ipairs(st.FX.Butterflies) do pe:Emit(12); pe.Enabled = false end
    for _, pe in ipairs(st.FX.Dust) do pe.Enabled = false end
    for _, b in ipairs(st.FX.Beams) do b.Enabled = false end

    for _, desc in ipairs(st.Model:GetDescendants()) do
        if desc:IsA("BasePart") then
            TweenService:Create(desc, TweenInfo.new(2.0, Enum.EasingStyle.Quad, Enum.EasingDirection.In), { Transparency = 1 }):Play()
        end
    end

    task.delay(2.2, function()
        if st.Conn then st.Conn:Disconnect() end
        if st.Model and st.Model.Parent then st.Model:Destroy() end
    end)
end

-- ========================================================================= --
-- [COMPACT OBSIDIAN & VOID VIOLET TEST BAR]
-- ========================================================================= --
local sg = Instance.new("ScreenGui", UI_PARENT)
sg.Name = "ZaynVoidButterflyUI"
sg.ResetOnSpawn = false

local bar = Instance.new("Frame", sg)
bar.Size = UDim2.new(0, 354, 0, 78)
bar.Position = UDim2.new(0.5, -177, 0.04, 0)
bar.BackgroundColor3 = Color3.fromRGB(13, 7, 24)
bar.BackgroundTransparency = 0.06
Instance.new("UICorner", bar).CornerRadius = UDim.new(0, 14)
local stroke = Instance.new("UIStroke", bar)
stroke.Color = VoidButterflyConfig.Colors.NeonViolet
stroke.Thickness = 1.5

local title = Instance.new("TextLabel", bar)
title.Size = UDim2.new(1, -30, 0, 26)
title.Position = UDim2.new(0, 12, 0, 2)
title.BackgroundTransparency = 1
title.Text = "🦋 ZAYN • VOID BUTTERFLY WINGS"
title.Font = Enum.Font.GothamBlack
title.TextSize = 10
title.TextColor3 = VoidButterflyConfig.Colors.MagicalPink
title.TextXAlignment = Enum.TextXAlignment.Left

local closeBtn = Instance.new("TextButton", bar)
closeBtn.Size = UDim2.new(0, 24, 0, 24)
closeBtn.Position = UDim2.new(1, -28, 0, 3)
closeBtn.BackgroundTransparency = 1
closeBtn.Text = "✕"
closeBtn.Font = Enum.Font.GothamBold
closeBtn.TextSize = 12
closeBtn.TextColor3 = Color3.fromRGB(215, 200, 235)
closeBtn.MouseButton1Click:Connect(function()
    VoidButterflyController.Unequip(true)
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

addBtn(10,  62, "SPAWN",   VoidButterflyConfig.Colors.RoyalPurple, Color3.fromRGB(255, 255, 255), function()
    if LocalPlayer.Character then VoidButterflyController.Equip(LocalPlayer.Character) end
end)
addBtn(77,  58, "IDLE",    VoidButterflyConfig.Colors.DeepViolet,  Color3.fromRGB(235, 225, 255), function()
    VoidButterflyController.SetMode("Idle")
end)
addBtn(140, 58, "FLY",     Color3.fromRGB(78, 28, 138),            Color3.fromRGB(245, 230, 255), function()
    VoidButterflyController.SetMode("Flying")
end)
addBtn(203, 72, "SPREAD",  VoidButterflyConfig.Colors.NeonViolet,  Color3.fromRGB(255, 255, 255), function()
    VoidButterflyController.SetMode("SpecialSpread")
end)
addBtn(280, 64, "DESPAWN", Color3.fromRGB(38, 16, 54),             VoidButterflyConfig.Colors.MagicalPink, function()
    VoidButterflyController.Unequip(false)
end)

-- Auto-Equip on Execute
if LocalPlayer.Character then
    VoidButterflyController.Equip(LocalPlayer.Character)
end
