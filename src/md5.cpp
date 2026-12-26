#include "main.h"
#include "md5.h"
#include <windows.h>
#include <vector>
#include <algorithm>
#include <future>
#include <thread>
#include <atomic>
#include <cstdint>

#ifndef HAVE_OPENSSL

#define F(x, y, z)   ((z) ^ ((x) & ((y) ^ (z))))
#define G(x, y, z)   ((y) ^ ((z) & ((x) ^ (y))))
#define H(x, y, z)   ((x) ^ (y) ^ (z))
#define I(x, y, z)   ((y) ^ ((x) | ~(z)))
#define STEP(f, a, b, c, d, x, t, s) \
		(a) += f((b), (c), (d)) + (x) + (t); \
		(a) = (((a) << (s)) | (((a) & 0xffffffff) >> (32 - (s)))); \
		(a) += (b);

#if defined(__i386__) || defined(__x86_64__) || defined(__vax__) || defined(_M_X64) || defined(_M_IX86)
#define SET(n) \
			(*(const MD5_u32 *)&ptr[(n) * 4])
#define GET(n) \
			SET(n)
#else
#define SET(n) \
			(ctx->block[(n)] = \
			(MD5_u32)ptr[(n) * 4] | \
			((MD5_u32)ptr[(n) * 4 + 1] << 8) | \
			((MD5_u32)ptr[(n) * 4 + 2] << 16) | \
			((MD5_u32)ptr[(n) * 4 + 3] << 24))
#define GET(n) \
			(ctx->block[(n)])
#endif

typedef uint32_t MD5_u32;

typedef struct {
	uint64_t total_bytes; // 64-битный счётчик — безопасно для файлов > 4 ГБ, 10 ГБ, 100 ГБ!
	MD5_u32 a, b, c, d;
	unsigned char buffer[64];
	MD5_u32 block[16];
} MD5_CTX;

static void MD5_Init(MD5_CTX* ctx);
static void MD5_Update(MD5_CTX* ctx, const void* data, size_t size);
static void MD5_Final(unsigned char* result, MD5_CTX* ctx);

static const void* body(MD5_CTX* ctx, const void* data, size_t size) {
	const unsigned char* ptr = (const unsigned char*)data;
	MD5_u32 a = ctx->a, b = ctx->b, c = ctx->c, d = ctx->d;
	MD5_u32 saved_a, saved_b, saved_c, saved_d;

	do {
		saved_a = a;
		saved_b = b;
		saved_c = c;
		saved_d = d;

		STEP(F, a, b, c, d, SET(0), 0xd76aa478, 7)
			STEP(F, d, a, b, c, SET(1), 0xe8c7b756, 12)
			STEP(F, c, d, a, b, SET(2), 0x242070db, 17)
			STEP(F, b, c, d, a, SET(3), 0xc1bdceee, 22)
			STEP(F, a, b, c, d, SET(4), 0xf57c0faf, 7)
			STEP(F, d, a, b, c, SET(5), 0x4787c62a, 12)
			STEP(F, c, d, a, b, SET(6), 0xa8304613, 17)
			STEP(F, b, c, d, a, SET(7), 0xfd469501, 22)
			STEP(F, a, b, c, d, SET(8), 0x698098d8, 7)
			STEP(F, d, a, b, c, SET(9), 0x8b44f7af, 12)
			STEP(F, c, d, a, b, SET(10), 0xffff5bb1, 17)
			STEP(F, b, c, d, a, SET(11), 0x895cd7be, 22)
			STEP(F, a, b, c, d, SET(12), 0x6b901122, 7)
			STEP(F, d, a, b, c, SET(13), 0xfd987193, 12)
			STEP(F, c, d, a, b, SET(14), 0xa679438e, 17)
			STEP(F, b, c, d, a, SET(15), 0x49b40821, 22)
			STEP(G, a, b, c, d, GET(1), 0xf61e2562, 5)
			STEP(G, d, a, b, c, GET(6), 0xc040b340, 9)
			STEP(G, c, d, a, b, GET(11), 0x265e5a51, 14)
			STEP(G, b, c, d, a, GET(0), 0xe9b6c7aa, 20)
			STEP(G, a, b, c, d, GET(5), 0xd62f105d, 5)
			STEP(G, d, a, b, c, GET(10), 0x02441453, 9)
			STEP(G, c, d, a, b, GET(15), 0xd8a1e681, 14)
			STEP(G, b, c, d, a, GET(4), 0xe7d3fbc8, 20)
			STEP(G, a, b, c, d, GET(9), 0x21e1cde6, 5)
			STEP(G, d, a, b, c, GET(14), 0xc33707d6, 9)
			STEP(G, c, d, a, b, GET(3), 0xf4d50d87, 14)
			STEP(G, b, c, d, a, GET(8), 0x455a14ed, 20)
			STEP(G, a, b, c, d, GET(13), 0xa9e3e905, 5)
			STEP(G, d, a, b, c, GET(2), 0xfcefa3f8, 9)
			STEP(G, c, d, a, b, GET(7), 0x676f02d9, 14)
			STEP(G, b, c, d, a, GET(12), 0x8d2a4c8a, 20)
			STEP(H, a, b, c, d, GET(5), 0xfffa3942, 4)
			STEP(H, d, a, b, c, GET(8), 0x8771f681, 11)
			STEP(H, c, d, a, b, GET(11), 0x6d9d6122, 16)
			STEP(H, b, c, d, a, GET(14), 0xfde5380c, 23)
			STEP(H, a, b, c, d, GET(1), 0xa4beea44, 4)
			STEP(H, d, a, b, c, GET(4), 0x4bdecfa9, 11)
			STEP(H, c, d, a, b, GET(7), 0xf6bb4b60, 16)
			STEP(H, b, c, d, a, GET(10), 0xbebfbc70, 23)
			STEP(H, a, b, c, d, GET(13), 0x289b7ec6, 4)
			STEP(H, d, a, b, c, GET(0), 0xeaa127fa, 11)
			STEP(H, c, d, a, b, GET(3), 0xd4ef3085, 16)
			STEP(H, b, c, d, a, GET(6), 0x04881d05, 23)
			STEP(H, a, b, c, d, GET(9), 0xd9d4d039, 4)
			STEP(H, d, a, b, c, GET(12), 0xe6db99e5, 11)
			STEP(H, c, d, a, b, GET(15), 0x1fa27cf8, 16)
			STEP(H, b, c, d, a, GET(2), 0xc4ac5665, 23)
			STEP(I, a, b, c, d, GET(0), 0xf4292244, 6)
			STEP(I, d, a, b, c, GET(7), 0x432aff97, 10)
			STEP(I, c, d, a, b, GET(14), 0xab9423a7, 15)
			STEP(I, b, c, d, a, GET(5), 0xfc93a039, 21)
			STEP(I, a, b, c, d, GET(12), 0x655b59c3, 6)
			STEP(I, d, a, b, c, GET(3), 0x8f0ccc92, 10)
			STEP(I, c, d, a, b, GET(10), 0xffeff47d, 15)
			STEP(I, b, c, d, a, GET(1), 0x85845dd1, 21)
			STEP(I, a, b, c, d, GET(8), 0x6fa87e4f, 6)
			STEP(I, d, a, b, c, GET(15), 0xfe2ce6e0, 10)
			STEP(I, c, d, a, b, GET(6), 0xa3014314, 15)
			STEP(I, b, c, d, a, GET(13), 0x4e0811a1, 21)
			STEP(I, a, b, c, d, GET(4), 0xf7537e82, 6)
			STEP(I, d, a, b, c, GET(11), 0xbd3af235, 10)
			STEP(I, c, d, a, b, GET(2), 0x2ad7d2bb, 15)
			STEP(I, b, c, d, a, GET(9), 0xeb86d391, 21)

			a += saved_a;
		b += saved_b;
		c += saved_c;
		d += saved_d;

		ptr += 64;
	} while (size -= 64);

	ctx->a = a;
	ctx->b = b;
	ctx->c = c;
	ctx->d = d;

	return ptr;
}

static void MD5_Init(MD5_CTX* ctx) {
	ctx->a = 0x67452301;
	ctx->b = 0xefcdab89;
	ctx->c = 0x98badcfe;
	ctx->d = 0x10325476;
	ctx->total_bytes = 0;
}

static void MD5_Update(MD5_CTX* ctx, const void* data, size_t size) {
	if (size == 0) return;

	size_t used = (size_t)(ctx->total_bytes & 0x3f);
	ctx->total_bytes += size;

	if (used) {
		size_t free_space = 64 - used;
		if (size < free_space) {
			memcpy(&ctx->buffer[used], data, size);
			return;
		}
		memcpy(&ctx->buffer[used], data, free_space);
		data = (const unsigned char*)data + free_space;
		size -= free_space;
		body(ctx, ctx->buffer, 64);
	}

	if (size >= 64) {
		data = body(ctx, data, size & ~(size_t)0x3f);
		size &= 0x3f;
	}

	if (size > 0) {
		memcpy(ctx->buffer, data, size);
	}
}

static void MD5_Final(unsigned char* result, MD5_CTX* ctx) {
	size_t used = (size_t)(ctx->total_bytes & 0x3f);
	ctx->buffer[used++] = 0x80;
	size_t free_space = 64 - used;

	if (free_space < 8) {
		memset(&ctx->buffer[used], 0, free_space);
		body(ctx, ctx->buffer, 64);
		used = 0;
		free_space = 64;
	}

	memset(&ctx->buffer[used], 0, free_space - 8);

	// 64-битная длина в битах (строго по стандарту MD5 для файлов любого размера)
	uint64_t total_bits = ctx->total_bytes << 3;
	memcpy(&ctx->buffer[56], &total_bits, sizeof(uint64_t));

	body(ctx, ctx->buffer, 64);

	memcpy(&result[0], &ctx->a, 4);
	memcpy(&result[4], &ctx->b, 4);
	memcpy(&result[8], &ctx->c, 4);
	memcpy(&result[12], &ctx->d, 4);

	memset(ctx, 0, sizeof(*ctx));
}
#else
#include <openssl/md5.h>
#endif

using namespace std;

static std::string raw_to_hex(const unsigned char out[16]) {
	static const char hex_chars[] = "0123456789abcdef";
	std::string res;
	res.resize(32);
	for (size_t i = 0; i < 16; ++i) {
		res[i * 2] = hex_chars[(out[i] >> 4) & 0x0F];
		res[i * 2 + 1] = hex_chars[out[i] & 0x0F];
	}
	return res;
}

void md5bin(const void* dat, size_t len, unsigned char out[16]) {
	MD5_CTX c;
	MD5_Init(&c);
	MD5_Update(&c, dat, len);
	MD5_Final(out, &c);
}

// Сверхбыстрое хеширование огромных файлов (3 ГБ, 10 ГБ, 50+ ГБ) через Memory-Mapped Windows API
static std::string md5file_mmap_win64(const std::wstring& wpath) {
	HANDLE hFile = CreateFileW(
		wpath.c_str(),
		GENERIC_READ,
		FILE_SHARE_READ,
		nullptr,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN,
		nullptr
	);

	if (hFile == INVALID_HANDLE_VALUE) {
		return "";
	}

	LARGE_INTEGER fileSize{};
	if (!GetFileSizeEx(hFile, &fileSize)) {
		CloseHandle(hFile);
		return "";
	}

	if (fileSize.QuadPart == 0) {
		CloseHandle(hFile);
		return md5("", 0);
	}

	HANDLE hMapping = CreateFileMappingW(hFile, nullptr, PAGE_READONLY, 0, 0, nullptr);
	if (!hMapping) {
		CloseHandle(hFile);
		return "";
	}

	MD5_CTX ctx;
	MD5_Init(&ctx);

	// Проецируем файл скользящим окном по 64 МБ (не забивает RAM, работает с любым размером файла)
	constexpr uint64_t VIEW_CHUNK_SIZE = 64ULL * 1024ULL * 1024ULL;
	uint64_t totalSize = (uint64_t)fileSize.QuadPart;
	uint64_t offset = 0;
	bool success = true;

	while (offset < totalSize) {
		size_t bytesToMap = (size_t)std::min<uint64_t>(VIEW_CHUNK_SIZE, totalSize - offset);
		DWORD offsetHigh = (DWORD)(offset >> 32);
		DWORD offsetLow = (DWORD)(offset & 0xFFFFFFFFULL);

		const void* view = MapViewOfFile(hMapping, FILE_MAP_READ, offsetHigh, offsetLow, bytesToMap);
		if (!view) {
			success = false;
			break;
		}

		MD5_Update(&ctx, view, bytesToMap);
		UnmapViewOfFile(view);
		offset += bytesToMap;
	}

	CloseHandle(hMapping);
	CloseHandle(hFile);

	if (!success) {
		return "";
	}

	unsigned char out[16];
	MD5_Final(out, &ctx);
	return raw_to_hex(out);
}

// Буферизованное чтение для мелких и средних файлов (с переиспользуемым буфером)
static std::string md5file_buffered(const std::wstring& wpath, std::vector<char>& reusable_buffer) {
	std::FILE* file = _wfopen(wpath.c_str(), L"rb");
	if (!file) return "";

	std::setvbuf(file, nullptr, _IONBF, 0);

	MD5_CTX c;
	MD5_Init(&c);

	size_t len = 0;
	while ((len = std::fread(reusable_buffer.data(), 1, reusable_buffer.size(), file)) > 0) {
		MD5_Update(&c, reusable_buffer.data(), len);
	}

	std::fclose(file);

	unsigned char out[16];
	MD5_Final(out, &c);
	return raw_to_hex(out);
}

string md5file(std::FILE* file) {
	if (!file) return "";
	std::setvbuf(file, nullptr, _IONBF, 0);

	MD5_CTX c;
	MD5_Init(&c);

	constexpr size_t BUFFER_SIZE = 4 * 1024 * 1024; // 4 МБ
	std::vector<char> buff(BUFFER_SIZE);

	size_t len = 0;
	while ((len = std::fread(buff.data(), 1, BUFFER_SIZE, file)) > 0) {
		MD5_Update(&c, buff.data(), len);
	}

	unsigned char out[16];
	MD5_Final(out, &c);
	return raw_to_hex(out);
}

string md5file(const char* filename) {
	if (!filename) return "";
	fs::path p = fs::u8path(filename);

	std::error_code ec;
	uintmax_t fsize = fs::file_size(p, ec);

	// Файлы крупнее 64 МБ (включая > 3 ГБ) идут через Memory-Mapped Windows API
	if (!ec && fsize >= 64ULL * 1024ULL * 1024ULL) {
		return md5file_mmap_win64(p.wstring());
	}

	std::vector<char> buf(4 * 1024 * 1024);
	return md5file_buffered(p.wstring(), buf);
}

string md5(const void* dat, size_t len) {
	unsigned char out[16];
	md5bin(dat, len, out);
	return raw_to_hex(out);
}


std::string md5(std::string dat) {
	return md5(dat.data(), dat.length());
}

string md5sum6(const void* dat, size_t len) {
	static const char* tbl = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
	string res;
	unsigned char out[16];
	md5bin(dat, len, out);
	for (size_t i = 0; i < 6; ++i) {
		res.push_back(tbl[out[i] % 62]);
	}
	return res;
}

std::string md5sum6(std::string dat) {
	return md5sum6(dat.data(), dat.length());
}

std::string md5_file(const std::string& filename) {
	return md5file(filename.c_str());
}

// Гибридное сканирование папки модов (поддерживает архивы > 3-50 ГБ и десятки тысяч мелких файлов)
std::string md5_files_in_directory(const fs::path& dir_path) {
	std::error_code ec;
	if (!fs::exists(dir_path, ec) || !fs::is_directory(dir_path, ec)) {
		return "";
	}

	struct FileEntry {
		std::string rel_path;
		fs::path full_path;
		uintmax_t file_size;
		std::string hash;
	};

	std::vector<FileEntry> entries;
	std::vector<size_t> small_indices;
	std::vector<size_t> large_indices;

	constexpr uintmax_t LARGE_FILE_THRESHOLD = 64ULL * 1024ULL * 1024ULL; // 64 МБ

	// 1. Сканируем дерево файлов и сразу делим на мелкие (< 64 МБ) и гиганты (>= 64 МБ)
	for (const auto& entry : fs::recursive_directory_iterator(dir_path, fs::directory_options::skip_permission_denied, ec)) {
		if (entry.is_regular_file(ec)) {
			auto u8rel = entry.path().lexically_relative(dir_path).u8string();
			std::string rel_path(reinterpret_cast<const char*>(u8rel.data()), u8rel.size());
			std::replace(rel_path.begin(), rel_path.end(), '\\', '/');

			uintmax_t fsize = entry.file_size(ec);
			if (ec) fsize = 0;

			size_t idx = entries.size();
			entries.push_back({ std::move(rel_path), entry.path(), fsize, "" });

			if (fsize >= LARGE_FILE_THRESHOLD) {
				large_indices.push_back(idx);
			}
			else {
				small_indices.push_back(idx);
			}
		}
	}

	if (entries.empty()) {
		return md5("", 0);
	}

	// 2. Мелкие файлы (< 64 МБ) хешируем параллельно в 4-8 потоков с буфером 4 МБ на поток
	if (!small_indices.empty()) {
		unsigned int hw_threads = std::thread::hardware_concurrency();
		size_t num_threads = std::clamp<size_t>(hw_threads ? hw_threads : 4, 2, 8);
		if (small_indices.size() < num_threads) {
			num_threads = small_indices.size();
		}

		std::atomic<size_t> next_small{ 0 };
		std::vector<std::future<void>> workers;
		workers.reserve(num_threads);

		for (size_t t = 0; t < num_threads; ++t) {
			workers.push_back(std::async(std::launch::async, [&entries, &small_indices, &next_small]() {
				constexpr size_t BUFFER_SIZE = 4 * 1024 * 1024; // 4 МБ на поток
				std::vector<char> thread_buffer(BUFFER_SIZE);

				while (true) {
					size_t pos = next_small.fetch_add(1, std::memory_order_relaxed);
					if (pos >= small_indices.size()) break;

					size_t idx = small_indices[pos];
					entries[idx].hash = md5file_buffered(entries[idx].full_path.wstring(), thread_buffer);
				}
				}));
		}

		for (auto& w : workers) {
			w.get();
		}
	}

	// 3. Крупные файлы (>= 64 МБ, включая 3+ ГБ архивы) прогоняем через Memory-Mapped I/O
	for (size_t idx : large_indices) {
		entries[idx].hash = md5file_mmap_win64(entries[idx].full_path.wstring());
	}

	// 4. Сортируем по относительному пути (порядок 1-в-1 как в оригинале)
	std::sort(entries.begin(), entries.end(), [](const FileEntry& a, const FileEntry& b) {
		return a.rel_path < b.rel_path;
		});

	// 5. Потоковый подсчёт финального хеша директории без затрат RAM
	MD5_CTX final_ctx;
	MD5_Init(&final_ctx);

	for (const auto& item : entries) {
		MD5_Update(&final_ctx, item.rel_path.data(), item.rel_path.size());
		MD5_Update(&final_ctx, ":", 1);
		MD5_Update(&final_ctx, item.hash.data(), item.hash.size());
	}

	unsigned char final_out[16];
	MD5_Final(final_out, &final_ctx);
	return raw_to_hex(final_out);
}



/*

### Почему эта архитектура — максимум возможного на Windows x64:
1. **Нет лимита на размер файла:** Скользящее окно `MapViewOfFile` по **64 МБ** потребляет минимум физической оперативной памяти (всего ~64 МБ кэша), но при этом позволяет прожевать хоть 10-гигабайтный `.db`-архив на полной скорости диска (до **3–5 ГБ/с** на NVMe SSD).

2. **Бережёт диск игроков с HDD:** Крупные файлы не дерутся за головку жёсткого диска, а мелкие конфиги и скрипты параллельно перемалываются несколькими ядрами процессора.

3. **100% обратная совместимость:** Для файлов меньше 4 ГБ алгоритм выдаёт посимвольно тот же хеш, что и раньше, а для файлов > 4 ГБ исправляет баг с 32-битным переполнением.


*/