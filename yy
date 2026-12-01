local req = request or http_request or (syn and syn.request) or (http and http.request)
local out = {}

local function test(name, opts)
	local ok, r = pcall(req, opts)
	if not ok then
		table.insert(out, name .. ": ERR -> " .. tostring(r):sub(1, 60))
		return
	end
	local code = r.StatusCode or r.Status or r.status_code or 0
	local body = tostring(r.Body or r.body or ""):gsub("[\r\n]+", " "):sub(1, 70)
	table.insert(out, name .. ": HTTP " .. tostring(code) .. " | " .. body)
end

-- 1. Check if Delta allows POST/PUT to normal sites (httpbin)
test("HTTPBIN_POST", {
	Url = "https://httpbin.org/post",
	Method = "POST",
	Headers = { ["Content-Type"] = "application/json" },
	Body = '{"test":1}',
})

-- 2. Check Firebase POST without override header
test("FB_POST_PLAIN", {
	Url = "https://maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app/ZAYN_V100_PRESENCE/1940790547.json",
	Method = "POST",
	Headers = { ["Content-Type"] = "application/json" },
	Body = '{"uid":"1940790547","online":true,"lastSeen":1796103000,"jobId":"test"}',
})

-- 3. Check Firebase PUT with User-Agent
test("FB_PUT_UA", {
	Url = "https://maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app/ZAYN_V100_PRESENCE/1940790547.json",
	Method = "PUT",
	Headers = { ["Content-Type"] = "application/json", ["User-Agent"] = "Mozilla/5.0" },
	Body = '{"uid":"1940790547","online":true,"lastSeen":1796103000,"jobId":"test"}',
})

local txt = table.concat(out, "\n")
print(txt)
if setclipboard then pcall(setclipboard, txt) end
