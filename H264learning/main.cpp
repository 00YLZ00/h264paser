#define _CRT_SECURE_NO_WARNINGS

#include<iostream>
#include <windows.h>
#include<vector>

#define MAX_SIZE 4096

int main()
{
	SetConsoleOutputCP(CP_UTF8);
	FILE* fp = fopen("D:\\ffmpeglearing\\BigBuckBunny_5min_output.h264", "rb");
	if (fp == nullptr) {
		printf("打开失败\n");
	}
	printf("打开成功\n");
	size_t byteread = 0;
	char buffer[MAX_SIZE];
	char mp[100][10] = {"","P","","","","IDR","","SPS","PPS"};

	int cnt = 0, flag = 0, count = 0, size = 0;
	while ((byteread = fread(buffer, 1, MAX_SIZE, fp)) > 0)
	{
		for (size_t i = 0; i < byteread; i++) {
			size++;
			if (buffer[i] == 0x00) cnt++;
			else if (buffer[i] == 0x01) {
				if (cnt == 2 || cnt == 3) {
					flag = 1;
					if (size && (size - cnt-1)) {
						printf("Size=%d\n", size - cnt - 1);
					}
					size = cnt;
				}
				cnt = 0;
			}
			else if (flag == 1) {
				printf("NALU #%d  %s ", ++count, mp[buffer[i] & (0x1F)], size);
				flag = 0;

			}
			else {
				if (cnt) cnt = 0;
			}
			
		}
	}
	return 0;
}