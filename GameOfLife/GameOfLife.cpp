#include "GameOfLife.h"

SIM_BEG;

using namespace bl;

/// ─────────────────────── project setup ───────────────────────

void GameOfLife_Project::UI::sidebar()
{
    /// use bl_pull(..) / bl_push(..) on all used GameOfLife_Project:: variables
    /// or bl_scoped(..) to pull/push automatically in the current scope
    /// custom types should have:
    ///   - an operator==(const T&) overload to avoid unnecessary syncing (use hashing if possible)
    ///   - an assignment overload and copy constructor
    
    bl_scoped(viewport_count);
    ImGui::SliderInt("Viewport Count", &viewport_count, 1, 8);
}

void GameOfLife_Project::projectPrepare(Layout& layout)
{
    /// create multiple instance of a single Scene, mount to separate viewports
    for (int i = 0; i < viewport_count; i++)
        layout << create<GameOfLife_Scene>();

    /// or create a single Scene instance and view on multiple Viewports
    //auto* scene = create<GameOfLife_Scene>();
    //for (int i = 0; i < viewport_count; ++i)
    //    layout << scene;
}

/// ─────────────────────── scene ───────────────────────

void GameOfLife_Scene::UI::sidebar()
{
    /// use bl_pull(..) / bl_push(..) on all used GameOfLife_Project:: variables
    /// or bl_scoped(..) to pull/push automatically in the current scope
    /// custom types should have:
    ///   - an operator==(const T&) overload to avoid unnecessary syncing (use hashing if possible)
    ///   - an assignment overload and copy constructor

    if (ImGui::CollapsingHeaderBox("View", true))
    {
        // imgui camera controls
        bl_scoped(camera);
        camera.populateUI();
        ImGui::EndCollapsingHeaderBox();
    }

    /// example: Scene variable input
    // bl_pull(gravity);
    // ImGui::SliderDouble("gravity", &gravity, 0.0, 10.0);
    // bl_push(gravity);

    /// example: Queue GameOfLife_Scene::foo() call
    // if (ImGui::Button("FOO"))
    // {
    //     bl_schedule([](GameOfLife_Scene& scene) {
    //         scene.foo("BAR");
    //     });
    // }

    /// example: UI-only, no sync needed
    // ImGui::Checkbox("option", &test_popup_open);
}

void GameOfLife_Scene::sceneStart()
{
    /// initialize scene
    for (int i = 0; i < 100000; i++)
    {
        game.set(rand() % 1000, rand() % 1000, true);
    }
}

void GameOfLife_Scene::sceneMounted(Viewport* ctx)
{
    // initialize viewport
    camera.setSurface(ctx);
    camera.setOriginViewportAnchor(Anchor::CENTER);
    camera.focusWorldRect(-10, -10, 110, 110);
    //camera.uiSetCurrentAsDefault();

    navigator.setTarget(camera);
    navigator.setDirectCameraPanning(true);
}

void GameOfLife_Scene::sceneDestroy()
{
    /// destroy scene (dynamically allocated resources, etc.)
}

void GameOfLife_Scene::sceneProcess()
{
    /// process scene once each frame (not per viewport)
    requestRedraw(true);
}

void GameOfLife_Scene::viewportProcess(
    [[maybe_unused]] Viewport* ctx,
    [[maybe_unused]] double dt)
{
    if (time++ % 10 == 0)
        game.step();

    ///bmp.setCamera(camera);
    ///bmp.setStageRect(ctx->left(), ctx->top(), ctx->width(), ctx->height());
    ///bmp.setRasterSize((int)ctx->width(), (int)ctx->height());
    ///bmp.forEachWorldPixel([&](int x, int y, double wx, double wy)
    ///{
    ///    (void)wx;
    ///    (void)wy;
    ///    (void)x;
    ///    (void)y;
    ///    bmp.setPixel(x, y, (u8)(bl::sin(wx) * 127 + 127), 0, 0);
    ///});
    
}

void GameOfLife_Scene::viewportDraw(Viewport* ctx) const
{
    /// draw scene on this viewport (no modifying sim state)
    ctx->transform(camera.getTransform());
    ctx->drawWorldAxis();

    //ctx->drawImage(bmp);
    game.forEach([&](int x, int y, bool value)
    {
        ctx->fillRect((f64)x, (f64)y, 1.0, 1.0, value ? Color::green : Color::red);
    });
}

void GameOfLife_Scene::onEvent(Event e)
{
    navigator.handleWorldNavigation(e, true);
}

void GameOfLife_Scene::onPointerDown(PointerEvent e) 
{
    (void)e;
    game.step();
}
//void GameOfLife_Scene::onPointerUp(PointerEvent e) {{}}
//void GameOfLife_Scene::onPointerMove(PointerEvent e) {{}}
//void GameOfLife_Scene::onWheel(PointerEvent e) {{}}
//void GameOfLife_Scene::onKeyDown(KeyEvent e) {{}}
//void GameOfLife_Scene::onKeyUp(KeyEvent e) {{}}

SIM_END;
