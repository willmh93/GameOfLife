#pragma once
#include <bitloop.h>
#include <unordered_map>

SIM_BEG;

using namespace bl;

template<typename T>
class UnboundedGrid
{
public:

    using UPosT = std::uint16_t;
    using SPosT = std::int16_t;
    using HashT = std::uint64_t;

    HashT coordHash(SPosT x, SPosT y) const noexcept
    {
        constexpr std::uint64_t stride = static_cast<std::uint64_t>(std::numeric_limits<UPosT>::max()) + 1;

        HashT ux = static_cast<HashT>(x - std::numeric_limits<SPosT>::min());
        HashT uy = static_cast<HashT>(y - std::numeric_limits<SPosT>::min());

        return (uy * stride) + ux;
    }

    void hashCoord(HashT hashed_coord, SPosT& x, SPosT& y) const noexcept
    {
        constexpr std::uint64_t stride = static_cast<std::uint64_t>(std::numeric_limits<UPosT>::max()) + 1;

        UPosT uy = static_cast<UPosT>(hashed_coord / stride);
        UPosT ux = static_cast<UPosT>(hashed_coord - (static_cast<std::uint64_t>(uy) * stride));

        x = static_cast<SPosT>(static_cast<std::int32_t>(ux) + static_cast<std::int32_t>(std::numeric_limits<SPosT>::min()));
        y = static_cast<SPosT>(static_cast<std::int32_t>(uy) + static_cast<std::int32_t>(std::numeric_limits<SPosT>::min()));
    }

private:

    std::unordered_map<HashT, T> cells;


public:

    bool contains(HashT hash) const noexcept
    {
        return cells.count(hash) >= 1;
    }
    bool contains(SPosT x, SPosT y) const noexcept
    {
        HashT hash = coordHash(x, y);
        return cells.count(hash) >= 1;
    }

    void set(HashT hash, const T& value)
    {
        cells[hash] = value;
    }
    void set(SPosT x, SPosT y, const T& value) noexcept
    {
        HashT hash = coordHash(x, y);
        cells[hash] = value;
    }

    T& get(HashT hash)
    {
        return cells.at(hash);
    }
    T& get(SPosT x, SPosT y)
    {
        HashT hash = coordHash(x, y);
        return cells.at(hash);
    }
    const T& get(HashT hash) const
    {
        return cells.at(hash);
    }
    const T& get(SPosT x, SPosT y) const
    {
        HashT hash = coordHash(x, y);
        return cells.at(hash);
    }

    void clear()
    {
        cells.clear();
    }
    void erase(SPosT x, SPosT y)
    {
        HashT hash = coordHash(x, y);
        cells.erase(hash);
    }

    template<typename Callback>
    void forEach(Callback&& callback) const
    {
        for (auto [hash, value] : cells)
        {
            if constexpr (std::is_invocable_r_v<void, Callback, SPosT, SPosT, T>)
            {
                SPosT x, y;
                hashCoord(hash, x, y);
                callback(x, y, get(hash));
            }
            else if constexpr (std::is_invocable_r_v<void, Callback, HashT, T>)
            {
                callback(hash, get(hash));
            }
        }
    }
};

class BoolGrid : public UnboundedGrid<bool>
{
public:

    using GridT = UnboundedGrid<bool>;
    using HashT = GridT::HashT;
    using PosT = GridT::SPosT;

    void set(HashT hash, bool value) noexcept
    {
        GridT::set(hash, value);
    }
    void set(int x, int y, bool value) noexcept
    {
        GridT::set(x, y, value);
    }

    bool get(HashT hash) const noexcept
    {
        if (!GridT::contains(hash))
            return false;

        return GridT::get(hash);
    }
    bool get(int x, int y) const noexcept
    {
        HashT hash = GridT::coordHash(x, y);

        if (!GridT::contains(hash))
            return false;

        return GridT::get(hash);
    }

    int countNeighbours(int x, int y) const
    {
        int n = 0;

        if (get(x - 1, y - 1)) n++;
        if (get(x, y - 1)) n++;
        if (get(x + 1, y - 1)) n++;
        if (get(x - 1, y)) n++;
        if (get(x + 1, y)) n++;
        if (get(x - 1, y + 1)) n++;
        if (get(x, y + 1)) n++;
        if (get(x + 1, y + 1)) n++;

        //for (PosT _y = y - 1; _y <= y + 1; _y++)
        //{
        //    for (PosT _x = x - 1; _x <= x + 1; _x++)
        //    {
        //        if (_x == x && _y == y)
        //            continue;
        //
        //        if (get(_x, _y))
        //        {
        //            n++;
        //        }
        //    }
        //}
        return n;
    }

    int countNeighbours(HashT hash) const
    {
        constexpr HashT stride = static_cast<HashT>(std::numeric_limits<BoolGrid::UPosT>::max()) + 1;
        constexpr HashT next_row = stride - 2;

        int n = 0;

        HashT h = hash - stride - 1;

        if (get(h++)) n++;
        if (get(h++)) n++;
        if (get(h))   n++;

        h += next_row;

        if (get(h)) n++;
        h += 2;
        if (get(h)) n++;

        h += next_row;

        if (get(h++)) n++;
        if (get(h++)) n++;
        if (get(h))   n++;

        return n;
    }
};

class GameOfLife
{
    BoolGrid grid;
    using HashT = BoolGrid::HashT;

public:

    void set(int x, int y, bool value) noexcept
    {
        grid.set(x, y, value);
    }

    bool get(int x, int y) const noexcept
    {
        return grid.get(x, y);
    }

    template<typename Callback>
    void forEach(Callback&& callback) const
    {
        grid.forEach(callback);
    }

    void step()
    {
        BoolGrid phase;

        constexpr HashT stride = static_cast<HashT>(std::numeric_limits<BoolGrid::UPosT>::max()) + 1;
        constexpr std::uint64_t next_row = stride - 2;

        // build up a map of cells to check
        grid.forEach([&](HashT hash, bool)
        {
            HashT h = hash - stride - 1;

            phase.set(h++, false);
            phase.set(h++, false);
            phase.set(h, false);

            h += next_row;

            phase.set(h, false);
            h += 2;
            phase.set(h, false);

            h += next_row;

            phase.set(h++, false);
            phase.set(h++, false);
            phase.set(h, false);
        });

        // update cells which are currently alive
        grid.forEach([&](HashT hash, bool)
        {
            phase.set(hash, true);
        });

        grid.clear();

        phase.forEach([&](HashT hash, bool alive)
        {
            //BoolGrid::SPosT x, y;
            //grid.hashCoord(hash, x, y);

            int n = phase.countNeighbours(hash);
            //int n = phase.countNeighbours(x, y);
            if (alive)
            {
                if (n <= 1 || n >= 4)
                    alive = false;
            }
            else
            {
                if (n == 3)
                    alive = true;
            }

            if (alive)
                grid.set(hash, true);
        });
        //phase.forEach([&](int x, int y, bool alive)
        //{
        //    int n = phase.countNeighbours(x, y);
        //    if (alive)
        //    {
        //        if (n <= 1 || n >= 4)
        //            alive = false;
        //    }
        //    else
        //    {
        //        if (n == 3)
        //            alive = true;
        //    }
        //
        //    if (alive)
        //        grid.set(x, y, true);
        //});
    }

    /*void step()
    {
        BoolGrid phase;

        // build up a map of cells to check
        grid.forEach([&](int x, int y, bool)
        {
            phase.set(x - 1, y - 1, false);
            phase.set(x    , y - 1, false);
            phase.set(x + 1, y - 1, false);
            phase.set(x - 1, y    , false);
            phase.set(x + 1, y    , false);
            phase.set(x - 1, y + 1, false);
            phase.set(x    , y + 1, false);
            phase.set(x + 1, y + 1, false);
        });

        // update cells which are currently alive
        grid.forEach([&](HashT hash, bool)
        {
            phase.set(hash, true);
        });

        grid.clear();
        phase.forEach([&](int x, int y, bool alive)
        {
            int n = phase.countNeighbours(x, y);
            if (alive)
            {
                if (n <= 1 || n >= 4)
                    alive = false;
            }
            else
            {
                if (n == 3)
                    alive = true;
            }

            if (alive)
                grid.set(x, y, true);
        });
    }*/
};

struct GameOfLife_Scene : public Scene<GameOfLife_Scene>
{
    CameraInfo       camera;
    CameraNavigator  navigator;
    
    /// ─────── Your variables ───────
    GameOfLife game;
    WorldImage bmp;
    int time = 0;

    /// ─────── Your methods ───────
    // void customMethod();

    /// ─────── Launch config (overridable by Project) ───────
    struct Config { /* double gravity = 9.8; */ };

    GameOfLife_Scene(Config& info [[maybe_unused]])
        // : gravity(info.gravity)
    {}

    /// ─────── Thread-safe UI for editing Scene inputs with ImGui ───────
    struct UI : BufferedInterfaceModel
    {
        using BufferedInterfaceModel::BufferedInterfaceModel;
        void sidebar() override; // ImGui Scene 
        //void overlay() override; // ImGui viewport overlay

        /// ─────── Your UI-only variables ───────
        // bool test_popup_open = false;
    };


    /// ─────── Scene methods ───────
    void sceneStart() override;
    void sceneMounted(Viewport* viewport) override;
    void sceneDestroy() override;
    void sceneProcess() override;

    /// ─────── Viewport methods ───────
    void viewportProcess(Viewport* ctx, double dt) override;
    void viewportDraw(Viewport* ctx) const override;

    /// ─────── Input handling ───────
    void onEvent(Event e) override; // All event types

    void onPointerDown(PointerEvent e) override;
    // void onPointerUp(PointerEvent e) override;
    // void onPointerMove(PointerEvent e) override;
    // void onWheel(PointerEvent e) override;
    // void onKeyDown(KeyEvent e) override;
    // void onKeyUp(KeyEvent e) override;
};

struct GameOfLife_Project : public Project<GameOfLife_Project>
{
    static ProjectInfo info() {
        // Categorize your project
        return ProjectInfo({ "New Projects", "GameOfLife" });
    }

    struct UI : BufferedInterfaceModel
    {
        using BufferedInterfaceModel::BufferedInterfaceModel;
        void sidebar();
        //void overlay();
    };

    int viewport_count = 1;

    void projectPrepare(Layout& layout) override;
};

SIM_END;
