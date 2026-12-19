#include <DirectXPackedVector.h>
#include <memory>
#include <charconv>

namespace penlight {
constexpr unsigned verticesPerStick = 11, listIndicesPerStick = 36, stripIndicesPerStick = 22;
constexpr unsigned colorCount = 5, poseCount = 2;

struct Header {
    char magic[4];
    uint32_t fps, sourceFrame, stopFrame, frames, sticks[2];
};
struct Vertex {
    float position[3], normal[3];
    uint8_t seed[4];
    float uv[2];
};
struct Color {
    float rgb[3], alpha, weight;
};
struct Pose {
    float weight, armPitch, armRoll, handPitch, handRoll, yaw;
    float elbow[3], armLength, handLength, armRandom[2], handRandom[2];
    float yawRandom, center[2];
};
struct Frame {
    float intensity;
    Color colors[colorCount];
    Pose poses[poseCount];
};
static_assert(sizeof(Header) == 28 && sizeof(Vertex) == 36 && sizeof(Frame) == 248);

struct Data {
    Header header{};
    float scale = 1.f, brightness = 1.f;
    std::vector<Frame> frames;
    std::array<std::vector<Vertex>, 2> vertices;
};
std::atomic<std::shared_ptr<const Data>> active;
std::atomic<int> configuredPv{-1};
std::mutex bufferLock;
thread_local bool drawing = false;
std::atomic<bool> loggedDraw{false}, loggedLayout{false}, loggedDrawMode{false};
constexpr bool diagnosticsEnabled = false;
void log(const std::string&) {}

enum DiagnosticCounter { SubmitMatch, HeaderMatch, Packet, ScopeQueue, ScopeFailure,
    ScopeEnter, DrawAttempt, InScope, WrongSession, MissingData, WrongTopology,
    Hidden, WrongLayout, BufferFailure, Replacement, NativeReset, CounterCount };
std::array<std::atomic<unsigned long long>, CounterCount> diagnosticCounts{};
std::atomic<unsigned long long> diagnosticGeneration{}, nextHeartbeat{};
std::atomic<std::int64_t> diagnosticClock{};
std::atomic<int> diagnosticClockPv{-1}, diagnosticClockState{-1};
std::atomic<unsigned long long> diagnosticClockWall{};
std::atomic<unsigned> diagnosticTick{}, diagnosticStride{}, diagnosticIndices{};
void count(DiagnosticCounter counter) { if constexpr (diagnosticsEnabled) ++diagnosticCounts[counter]; }
void heartbeat() {
    if constexpr (!diagnosticsEnabled) return;
    if (configuredPv.load() < 0) return;
    const auto now = GetTickCount64();
    auto next = nextHeartbeat.load();
    if (now < next || !nextHeartbeat.compare_exchange_strong(next,now + 2000)) return;
    static constexpr const char* names[] = {"submit","header","packet","scope_queue","scope_fail",
        "scope_enter","draw","in_scope","wrong_session","missing_data","topology_fail",
        "hidden","layout_fail","buffer_fail","replacement","native_reset"};
    std::string line = "STATUS wall_ms=" + std::to_string(now)
        + " generation=" + std::to_string(diagnosticGeneration.load())
        + " configured_pv=" + std::to_string(configuredPv.load())
        + " render_pv=" + std::to_string(current_pv.load())
        + " render_ns=" + std::to_string(current_time_ns.load())
        + " clock_pv=" + std::to_string(diagnosticClockPv.load())
        + " clock_ns=" + std::to_string(diagnosticClock.load())
        + " clock_state=" + std::to_string(diagnosticClockState.load())
        + " clock_age_ms=" + std::to_string(now - diagnosticClockWall.load())
        + " ending=" + std::to_string(mm_pv_session.ending(current_pv.load()))
        + " sample=" + std::to_string(diagnosticTick.load())
        + " stride=" + std::to_string(diagnosticStride.load())
        + " indices=" + std::to_string(diagnosticIndices.load());
    for (unsigned i=0;i<CounterCount;++i)
        line += " " + std::string(names[i]) + "=" + std::to_string(diagnosticCounts[i].load());
    log(line);
}

std::shared_ptr<const Data> load(const std::filesystem::path& file, float scale, float brightness) {
    std::ifstream input(file, std::ios::binary);
    auto data = std::make_shared<Data>();
    data->scale = scale;
    data->brightness = brightness;
    auto& h = data->header;
    if (!input.read(reinterpret_cast<char*>(&h), sizeof(h)) ||
        std::memcmp(h.magic, "PLT1", 4) || h.fps != 60 || h.frames == 0 ||
        h.frames > 60000 || h.stopFrame != h.frames - 1)
        return {};
    for (auto count : h.sticks)
        if (!count || count > UINT16_MAX / verticesPerStick)
            return {};
    if (h.sticks[0] == h.sticks[1]) return {};
    data->frames.resize(h.frames);
    if (!input.read(reinterpret_cast<char*>(data->frames.data()), h.frames * sizeof(Frame)))
        return {};
    for (size_t batch = 0; batch < data->vertices.size(); ++batch) {
        auto& vertices = data->vertices[batch];
        vertices.resize(h.sticks[batch] * verticesPerStick);
        if (!input.read(reinterpret_cast<char*>(vertices.data()), vertices.size() * sizeof(Vertex)))
            return {};
    }
    if (input.peek() != std::char_traits<char>::eof()) return {};
    return data;
}

std::string configure(int pv) {
    const auto generation = ++diagnosticGeneration;
    log("CONFIG generation=" + std::to_string(generation)
        + " previous_pv=" + std::to_string(configuredPv.load())
        + " requested_pv=" + std::to_string(pv)
        + " render_ns=" + std::to_string(current_time_ns.load())
        + " wall_ms=" + std::to_string(GetTickCount64()));
    std::string name;
    float scale = 1.f, brightness = 1.f;
    const std::regex key("^\\s*pv_0*" + std::to_string(pv) +
        R"(\.penlight\s*=\s*([A-Za-z0-9_]+)\s*(?:#.*)?$)", std::regex::icase);
    const std::regex valueKey("^\\s*pv_0*" + std::to_string(pv) +
        R"(\.penlight_(scale|brightness)\s*=\s*([0-9]+(?:\.[0-9]+)?)\s*(?:#.*)?$)",
        std::regex::icase);
    if (pv >= 0) {
        for (auto file : {L"pv_db.txt", L"mdata_pv_db.txt", L"mod_pv_db.txt"}) {
            std::ifstream input(mod_directory / L"rom" / file);
            for (std::string line; std::getline(input, line); ) {
                std::smatch match;
                if (std::regex_match(line, match, key)) name = match[1];
                if (std::regex_match(line, match, valueKey)) {
                    const auto value = match.str(2);
                    float candidate{};
                    auto parsed = std::from_chars(value.data(), value.data() + value.size(), candidate);
                    if (parsed.ec == std::errc{} && candidate > 0.f && candidate <= 32.f) {
                        auto& setting = _stricmp(match.str(1).c_str(), "scale") == 0 ? scale : brightness;
                        setting = candidate;
                    }
                }
            }
        }
    }
    std::shared_ptr<const Data> data;
    if (!name.empty()) {
        data = load(mod_directory / L"rom" / L"penlight" / (name + ".plight"), scale, brightness);
        if (data) {
            const auto& h = data->header;
            log("DATA fps=" + std::to_string(h.fps) + " source_frame=" + std::to_string(h.sourceFrame)
                + " stop_frame=" + std::to_string(h.stopFrame) + " frames=" + std::to_string(h.frames)
                + " batch0_sticks=" + std::to_string(h.sticks[0])
                + " batch1_sticks=" + std::to_string(h.sticks[1]));
            loggedDraw = false;
            loggedLayout = false;
            loggedDrawMode = false;
            log("PV " + std::to_string(pv) + " set " + name + " loaded, stick scale " + std::to_string(scale) + ", brightness " + std::to_string(brightness));
        } else {
            log("PV " + std::to_string(pv) + " set " + name + ": data read failed");
            name.clear();
        }
    }
    configuredPv.store(data ? pv : -1);
    active.store(std::move(data));
    return name;
}
void reset() {
    if (configuredPv.load() >= 0)
        log("RESET generation=" + std::to_string(diagnosticGeneration.load())
            + " pv=" + std::to_string(configuredPv.load())
            + " render_ns=" + std::to_string(current_time_ns.load()));
    configuredPv.store(-1);
    active.store({});
}

struct Vec3 { float x, y, z; };
Vec3 operator+(Vec3 a, Vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
Vec3 operator-(Vec3 a, Vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
Vec3 operator*(Vec3 v, float scale) { return {v.x * scale, v.y * scale, v.z * scale}; }

struct Rotation {
    float cp, sp, cr, sr, cy, sy;
    Rotation(float pitch, float roll, float yaw) :
        cp(std::cos(pitch)), sp(std::sin(pitch)), cr(std::cos(roll)), sr(std::sin(roll)),
        cy(std::cos(yaw)), sy(std::sin(yaw)) {}
    Vec3 apply(Vec3 v) const {
        const Vec3 p{v.x, cp*v.y - sp*v.z, sp*v.y + cp*v.z};
        const Vec3 r{cr*p.x - sr*p.y, sr*p.x + cr*p.y, p.z};
        return {cy*r.x + sy*r.z, r.y, -sy*r.x + cy*r.z};
    }
};
float unit(uint8_t x) { return x / 255.f; }
float noise(uint8_t x) { return 2.f * unit(x) - 1.f; }

template<class T> const T& choose(const T* values, unsigned count, float seed) {
    float sum = 0;
    for (unsigned i = 0; i < count; i++) sum += std::max(values[i].weight, 0.f);
    float pick = seed * sum;
    for (unsigned i = 0; i + 1 < count; i++) {
        pick -= std::max(values[i].weight, 0.f);
        if (pick < 0) return values[i];
    }
    return values[count - 1];
}

template<class T> void write(uint8_t* bytes, const T& value) {
    std::memcpy(bytes, &value, sizeof(value));
}

void write_batch(uint8_t* output, unsigned stride, const std::vector<Vertex>& input, const Frame& frame, float scale, float brightness) {
    using namespace DirectX::PackedVector;
    // PenlightParameter initializes ROTATION_MULTIPLIER to 1.7f and
    // applies it to the four pitch/roll inputs, before upload to the shader.
    constexpr float rotationMultiplier = 1.7f;
    for (size_t first = 0; first < input.size(); first += verticesPerStick) {
        const auto& seed = input[first].seed;
        const auto& color = choose(frame.colors, colorCount, unit(seed[0]));
        const auto& pose = choose(frame.poses, poseCount, unit(seed[1]));
        const float jitter = noise(seed[2]), jitter2 = noise(seed[3]);
        Vec3 pivot{input[first].position[0], input[first].position[1], input[first].position[2]};
        float minx = pivot.x, maxx = pivot.x, minz = pivot.z, maxz = pivot.z;
        for (unsigned i = 1; i < verticesPerStick; i++) {
            const auto& v = input[first+i].position;
            minx = std::min(minx, v[0]); maxx = std::max(maxx, v[0]);
            minz = std::min(minz, v[2]); maxz = std::max(maxz, v[2]);
            pivot.y = std::min(pivot.y, v[1]);
        }
        pivot.x = .5f * (minx + maxx);
        pivot.z = .5f * (minz + maxz);
        const float facing = std::atan2(-pose.center[0] - pivot.x, pose.center[1] - pivot.z);
        const float yaw = facing + pose.yaw + jitter2 * pose.yawRandom;
        const Rotation arm(rotationMultiplier * (pose.armPitch + .25f*jitter*pose.armRandom[0]),
            -rotationMultiplier * (pose.armRoll + .25f*jitter2*pose.armRandom[1]), yaw);
        const Rotation hand(rotationMultiplier * (pose.armPitch + pose.handPitch + .25f*jitter*pose.handRandom[0]),
            -rotationMultiplier * (pose.armRoll + pose.handRoll + .25f*jitter2*pose.handRandom[1]), yaw);
        const Vec3 shift = (arm.apply({0, pose.armLength, 0}) - Vec3{0, pose.armLength, 0}) +
            (hand.apply({0, pose.handLength, 0}) - Vec3{0, pose.handLength, 0}) +
            Vec3{-pose.elbow[0], pose.elbow[1] - 1.f, pose.elbow[2]};
        const float gain = brightness * frame.intensity * color.alpha;
        const float rgba[4] = {
            std::max(0.f, color.rgb[0]) * gain,
            std::max(0.f, color.rgb[1]) * gain,
            std::max(0.f, color.rgb[2]) * gain, 1.f
        };
        for (unsigned i = 0; i < verticesPerStick; i++, output += stride) {
            const auto& v = input[first + i];
            const Vec3 p{v.position[0], v.position[1], v.position[2]};
            const Vec3 n{v.normal[0], v.normal[1], v.normal[2]};
            // Original mesh is already oriented around the stage. Rotate its
            // local offsets into the arm basis and back around the seat pivot.
            const auto local = [&](Vec3 d) {
                return hand.apply({hand.cy*d.x - hand.sy*d.z, d.y, hand.sy*d.x + hand.cy*d.z});
            };
            write(output, pivot + shift + local((p - pivot) * scale));
            const Vec3 normal = local(n);
            if (stride == 48) {
                write(output + 12, normal);
                write(output + 24, v.uv);
                write(output + 32, rgba);
            } else {
                unsigned uvOffset = 20;
                if (stride == 32) {
                    const int16_t xyz[4] = {
                        int16_t(std::clamp(normal.x, -1.f, 1.f) * 32767),
                        int16_t(std::clamp(normal.y, -1.f, 1.f) * 32767),
                        int16_t(std::clamp(normal.z, -1.f, 1.f) * 32767), 0
                    };
                    write(output + 12, xyz);
                } else {
                    auto packed = [](float q) { return uint32_t(int(std::clamp(q, -1.f, 1.f) * 511)) & 1023; };
                    write(output + 12, packed(normal.x) | (packed(normal.y)<<10) | (packed(normal.z)<<20));
                    uvOffset = 16;
                }
                const uint16_t uv[] = {XMConvertFloatToHalf(v.uv[0]), XMConvertFloatToHalf(v.uv[1])};
                uint16_t half[4];
                for (unsigned j = 0; j < 4; j++) half[j] = XMConvertFloatToHalf(rgba[j]);
                write(output + uvOffset, uv);
                write(output + uvOffset + 4, half);
            }
        }
    }
}

struct Buffer {
    ID3D11Buffer* gpu{};
    std::weak_ptr<const Data> source;
    std::vector<uint8_t> bytes;
    unsigned tick{}, stride{};
    ~Buffer() { drop(gpu); }
};
std::array<Buffer, 2> buffers;

struct DrawScope {
    ID3D11DeviceContext* context;
    ID3D11Buffer* old{};
    UINT stride{}, offset{};
    bool replaced = false, omit = false;

    DrawScope(ID3D11DeviceContext* c, UINT indexCount) : context(c) {
        if (configuredPv.load() < 0) return;
        count(DrawAttempt);
        if (!drawing) return;
        count(InScope);
        const int pv = current_pv.load();
        if (configuredPv.load() != pv || !mm_pv_session.allows(pv)) { count(WrongSession); return; }
        auto data = active.load();
        if (!data) { count(MissingData); return; }
        const auto& h = data->header;
        D3D11_PRIMITIVE_TOPOLOGY topology;
        c->IAGetPrimitiveTopology(&topology);
        const auto countMatches = [&](unsigned sticks) {
            if (topology == D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
                return indexCount == sticks * listIndicesPerStick;
            if (topology != D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP)
                return false;
            // MM+ normalizes each pair of bridge indices to one restart cut.
            const auto restartCount = sticks * (stripIndicesPerStick - 1) - 1;
            return indexCount == sticks * stripIndicesPerStick - 2 ||
                   indexCount == restartCount || indexCount == restartCount - 1;
        };
        unsigned batch = 0;
        while (batch < 2 && !countMatches(h.sticks[batch])) batch++;
        if (batch == 2) {
            count(WrongTopology);
            if (!loggedDrawMode.exchange(true))
                log("Unexpected native penlight draw: count "+std::to_string(indexCount)+
                    ", topology "+std::to_string(topology));
            return;
        }
        const double t = std::max<int64_t>(0, current_time_ns.load()) * (double(h.fps) / 1e9);
        const auto tick = unsigned(std::min(t + .5, double(h.stopFrame)));
        diagnosticTick.store(tick);
        diagnosticIndices.store(indexCount);
        const auto& frame = data->frames[tick];
        omit = tick >= h.stopFrame || std::all_of(std::begin(frame.colors), std::end(frame.colors),
            [](const Color& c) { return c.alpha <= 0.f; });
        if (omit) { count(Hidden); return; }

        c->IAGetVertexBuffers(0, 1, &old, &stride, &offset);
        diagnosticStride.store(stride);
        if (!old || (stride != 48 && stride != 32 && stride != 28)) {
            count(WrongLayout);
            if (!loggedLayout.exchange(true))
                log("Unrecognized native vertex layout: stride " + std::to_string(stride));
            return;
        }
        auto& vertices = data->vertices[batch];
        std::lock_guard guard(bufferLock);
        auto& cached = buffers[batch];
        auto& buffer = cached.gpu;
        if (cached.source.lock() != data || cached.tick != tick || cached.stride != stride) {
            cached.bytes.resize(vertices.size() * stride);
            write_batch(cached.bytes.data(), stride, vertices, frame, data->scale, data->brightness);
            cached.source = data;
            cached.tick = tick;
            cached.stride = stride;
        }
        ID3D11Device* device{};
        c->GetDevice(&device);
        if (buffer) {
            D3D11_BUFFER_DESC desc{};
            ID3D11Device* owner{};
            buffer->GetDesc(&desc);
            buffer->GetDevice(&owner);
            if (owner != device || desc.ByteWidth != vertices.size() * stride) drop(buffer);
            drop(owner);
        }
        if (!buffer && device) {
            D3D11_BUFFER_DESC desc{};
            desc.ByteWidth = UINT(vertices.size() * stride);
            desc.Usage = D3D11_USAGE_DYNAMIC;
            desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
            desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
            device->CreateBuffer(&desc, nullptr, &buffer);
        }
        drop(device);
        D3D11_MAPPED_SUBRESOURCE map{};
        if (!buffer || FAILED(c->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &map))) {
            count(BufferFailure); return;
        }
        std::memcpy(map.pData, cached.bytes.data(), cached.bytes.size());
        c->Unmap(buffer, 0);
        const UINT zero = 0;
        c->IASetVertexBuffers(0, 1, &buffer, &stride, &zero);
        replaced = true;
        count(Replacement);
        if (!loggedDraw.exchange(true))
            log("PV " + std::to_string(pv) + " penlight draw at frame " + std::to_string(tick) +
                ", indices " + std::to_string(indexCount) + ", stride " + std::to_string(stride));
    }

    ~DrawScope() {
        if (replaced) context->IASetVertexBuffers(0, 1, &old, &stride, &offset);
        drop(old);
    }
    INT base(INT original) const { return replaced ? 0 : original; }
};
}
