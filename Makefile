all:
	g++ Principal.cpp \
	-std=c++17 \
	-I/home/user/librerias/opencv_final/include/opencv4/ \
	-L/home/user/librerias/opencv_final/lib/ \
	-lopencv_core -lopencv_highgui -lopencv_imgproc -lopencv_imgcodecs -lopencv_video -lopencv_videoio \
	-pthread \
	-o principal.bin

run:
	./principal.bin