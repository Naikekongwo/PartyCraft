#include "PartyCraft/PartyCraft.hpp"
#include "OpenCore.hpp"
#include "PartyCraft/Stage/PreloadStage.hpp"
#include <exception>
#include <memory>

void PartyCraft::StartUp()
{
    // 初始化PartyCraft
    (void)OpenEngine::getInstance();

    auto &OCore = OpenEngine::getInstance();

    if (!OCore.Initialize())
    {
        LOG("OpenCore 引擎在初始化时出现问题");
        return;
    }

    auto timer = OCore.getTimer();
    auto sCon = OCore.getStageController();

    auto preloadStage = std::make_unique<PreloadStage>(timer, sCon);

    GraphicsInfo gInfo;
    gInfo.nearestScaling = false;
    gInfo.resolutionWidth = 3840;
    gInfo.resolutionHeight = 2160;
    gInfo.targetFrameRate = 30;
    gInfo.keepRatio = true;
    gInfo.resizable = false;

    auto PartyCraftInfo = std::make_unique<GameInfo>();
    PartyCraftInfo->_graphicsInfo = gInfo;
    PartyCraftInfo->beta = true;
    PartyCraftInfo->version_major = 0;
    PartyCraftInfo->version_minor = 1;
    PartyCraftInfo->entranceStage = std::move(preloadStage);
    PartyCraftInfo->gameName = "PartyCraft 打包工具";

    OCore.GameRegistry(std::move(PartyCraftInfo));

    try
    {
        OCore.MainLoop();
        OCore.CleanUp();
    }
    catch (std::exception e)
    {
        std::cout << e.what() << std::endl;
        return;
    }
}