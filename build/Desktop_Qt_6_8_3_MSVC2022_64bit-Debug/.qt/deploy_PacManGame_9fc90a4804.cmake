include("D:/QtProjects/homework2/PacManGame/build/Desktop_Qt_6_8_3_MSVC2022_64bit-Debug/.qt/QtDeploySupport.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/PacManGame-plugins.cmake" OPTIONAL)
set(__QT_DEPLOY_I18N_CATALOGS "qtbase")

qt6_deploy_runtime_dependencies(
    EXECUTABLE D:/QtProjects/homework2/PacManGame/build/Desktop_Qt_6_8_3_MSVC2022_64bit-Debug/PacManGame.exe
    GENERATE_QT_CONF
)
