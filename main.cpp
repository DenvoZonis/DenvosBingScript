#include<iostream>
#include<Windows.h>
#include <chrono>
#include <thread>
using namespace std;

HWND browserHwnd = NULL;

//通过遍历寻找窗口的回调函数.
BOOL CALLBACK EnumWindowsProc(HWND hwnd, LPARAM lparam) {
	char windowText[256];
	if (GetWindowTextA(hwnd, windowText, 256)) {
		//Edge:Microsoft? Edge
		//Chrome:Google Chrome
		if (strstr(windowText, "Google Chrome") != NULL) {
			cout << "找到所需窗口!窗口名:" << windowText << endl;
			browserHwnd = hwnd;
			return false;
		}
	}
	return true;
}

//模拟鼠标点击一个位置.
void mouseClick(int x, int y) {
	SetCursorPos(x, y);
	mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
	this_thread::sleep_for(chrono::milliseconds(200));
	mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
	this_thread::sleep_for(chrono::milliseconds(500));
}

int main(int argc, char** argv) {
	cout << "Hello,world!" << endl;
	cout << argv[0] << endl;

	system("start \"C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe\" https://cn.bing.com");
	//system("start \"C:\\Program Files(x86)\\Microsoft\\Edge\\Application\\msedge.exe\" https://cn.bing.com");
	//等待15秒,使浏览器有充分的时间加载
	this_thread::sleep_for(chrono::seconds(15));
	while (true) {
		cout << "尝试获取窗口..." << endl;
		EnumWindows(EnumWindowsProc, NULL);
		if (browserHwnd == NULL) {
			cout << "未找到窗口!等待3s后重试..." << endl;
			this_thread::sleep_for(chrono::seconds(3));
		}
		else {
			break;
		}
	}
	//调整浏览器的窗口位置和大小,再等待3s，以便窗口内容有时间产生变化.
	ShowWindow(browserHwnd, SW_RESTORE);
	SetWindowPos(browserHwnd, HWND_TOP, 0, 0, 960, 1080, SWP_NOZORDER | SWP_NOACTIVATE);
	this_thread::sleep_for(chrono::seconds(3));
	//点击扩展按钮触发脚本.
	mouseClick(800, 60);
	this_thread::sleep_for(chrono::seconds(1));
	mouseClick(547, 157);
	//等待自动化结束,关闭程序和电脑.
	this_thread::sleep_for(chrono::minutes(20));
	SendMessage(browserHwnd, WM_CLOSE, 0, 0);
	this_thread::sleep_for(chrono::seconds(3));
	system("shutdown -s -t 0");
	return 0;
}