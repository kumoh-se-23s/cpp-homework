#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#define TARGET_CRC 0x1AE08852U
#define NUM_COUNT 24

uint32_t crc32_table[256];

// 1. 표준 IEEE 802.3 CRC-32 룩업 테이블 생성
void init_crc32_table(void) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int j = 0; j < 8; j++) {
            if (c & 1) {
                c = 0xEDB88320U ^ (c >> 1);
            } else {
                c >>= 1;
            }
        }
        crc32_table[i] = c;
    }
}

// 2. 룩업 테이블 기반 초고속 CRC-32 계산
static inline uint32_t compute_crc32(const uint8_t *buf, size_t len) {
    uint32_t crc = 0xFFFFFFFFU;
    for (size_t i = 0; i < len; i++) {
        crc = crc32_table[(crc ^ buf[i]) & 0xFF] ^ (crc >> 8);
    }
    return crc ^ 0xFFFFFFFFU;
}

// 3. 재귀(DFS)를 이용한 고속 브루트포스 탐색
// buf: 전체 파일 바이트 배열, pos_idx: 둘째 줄 숫자 위치 배열, depth: 현재 탐색 중인 숫자 인덱스
bool dfs_search(uint8_t *buf, size_t total_len, const size_t *pos_idx, int depth, int max_digit) {
    if (depth == NUM_COUNT) {
        if (compute_crc32(buf, total_len) == TARGET_CRC) {
            printf("\n[일치하는 원본 데이터 발견!]\n");
            printf("----------------------------------------\n");
            fwrite(buf, 1, total_len, stdout);
            printf("\n----------------------------------------\n");
            return true;
        }
        return false;
    }

    // 현재 자리에 '1' ~ max_digit 까지 대입
    for (int d = 1; d <= max_digit; d++) {
        buf[pos_idx[depth]] = (uint8_t)('0' + d);
        if (dfs_search(buf, total_len, pos_idx, depth + 1, max_digit)) {
            return true; // 찾으면 즉시 종료 (모두 찾으려면 return true 제거)
        }
    }
    return false;
}

int main(void) {
    init_crc32_table();

    // 1.txt 원본 포맷 검증
    const char *sample = "1\r\n1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4, 5, 1, 2, 3, 4";
    printf("원본 1.txt CRC-32 검증: %08X\n", compute_crc32((const uint8_t *)sample, strlen(sample)));

    // 탐색용 버퍼 초기화 (1.txt와 동일한 구조: "X\r\n1, 2, ..., 4")
    uint8_t buf[128];
    size_t pos_idx[NUM_COUNT]; // 둘째 줄 각 숫자가 위치한 바이트 인덱스 저장

    buf[0] = '1';
    buf[1] = '\r';
    buf[2] = '\n';

    size_t cursor = 3;
    for (int i = 0; i < NUM_COUNT; i++) {
        pos_idx[i] = cursor;
        buf[cursor++] = '1'; // 초기값
        if (i < NUM_COUNT - 1) {
            buf[cursor++] = ',';
            buf[cursor++] = ' ';
        }
    }
    size_t total_len = cursor; // 총 73바이트

    // 탐색 시작 (맨 윗줄: 3, 4, 5)
    int top_candidates[] = {3, 4, 5};

    for (int t = 0; t < 3; t++) {
        int top = top_candidates[t];
        buf[0] = (uint8_t)('0' + top);
        printf("맨 윗줄 = %d 탐색 중...\n", top);

        // [중요] 둘째 줄 숫자의 최대 범위 설정
        // 기본값: 1~5 (경우의 수 5^24).
        // 만약 둘째 줄 숫자도 맨 윗줄(top) 이하의 값만 나온다면 max_digit을 top으로 변경하세요.
        int max_digit = 5;

        // ※ 주의: 24자리를 처음부터 끝까지 1~5로 모두 돌리면 5^24(약 5.9경)번 연산이 필요합니다.
        // 앞부분 일부가 고정되어 있다면 아래 depth 시작점을 0 대신 고정된 개수(예: 15)로 변경하세요.
        int start_depth = 0;

        // 앞부분을 sample과 동일하게 고정할 경우 아래 주석 해제
        /*
        memcpy(buf + 3, sample + 3, total_len - 3);
        start_depth = 16; // 앞 16개 숫자는 고정, 뒤 8개(5^8 = 390,625가지)만 탐색
        */

        if (dfs_search(buf, total_len, pos_idx, start_depth, max_digit)) {
            return 0;
        }
    }

    printf("일치하는 값을 찾지 못했습니다.\n");
    return 0;
}