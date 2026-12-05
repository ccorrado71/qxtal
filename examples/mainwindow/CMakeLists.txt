add_executable(qxtal_viewer
    main.cpp
    MainWindow.h
    MainWindow.cpp
)
target_link_libraries(qxtal_viewer PRIVATE qxtal_core qxtal_io)
