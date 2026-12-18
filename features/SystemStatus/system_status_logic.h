#ifndef APEX_SYSTEM_STATUS_LOGIC_H
#define APEX_SYSTEM_STATUS_LOGIC_H

// Pure rules for SystemStatus. No Windows types live here, so the gate can exercise the same
// visibility and number-formatting code that the DLL uses.

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>

#include "almanac_data.h"

namespace apex {
namespace system_status {

enum Metric : unsigned
{
  kDownload = 1u << 0,
  kUpload = 1u << 1,
  kCpu = 1u << 2,
  kMemory = 1u << 3,
  kStorage = 1u << 4,
  kGpu = 1u << 5,
  kIp = 1u << 6,
  kClock = 1u << 7,
  kDate = 1u << 8,
  kLunar = 1u << 9,
};

constexpr unsigned kAllMetrics = (1u << 10) - 1u;

// The first-run row is intentionally small. Every other item is one switch away, and a fresh install
// should show the status people look at most without turning the taskbar into a wall of telemetry.
constexpr unsigned kDefaultVisible = kDownload | kUpload | kCpu | kMemory | kClock;

inline bool ParseBool(const char *text, bool *out)
{
  if (!text || !out)
    return false;
  if (!std::strcmp(text, "1") || !_stricmp(text, "true") || !_stricmp(text, "on") ||
      !_stricmp(text, "yes"))
  {
    *out = true;
    return true;
  }
  if (!std::strcmp(text, "0") || !_stricmp(text, "false") || !_stricmp(text, "off") ||
      !_stricmp(text, "no"))
  {
    *out = false;
    return true;
  }
  return false;
}

inline unsigned SetVisible(unsigned bits, unsigned metric, bool visible)
{
  return visible ? (bits | metric) : (bits & ~metric);
}

inline bool IsVisible(unsigned bits, unsigned metric)
{
  return (bits & metric) != 0;
}

inline unsigned VisibleCount(unsigned bits)
{
  unsigned count = 0;
  while (bits)
  {
    bits &= bits - 1u;
    ++count;
  }
  return count;
}

// Rates are shown in the unit that keeps the number readable. 1024 is the boundary because these
// are byte counters from the network stack; the suffix makes the base explicit to the reader.
inline void FormatRate(double bytesPerSecond, char *out, int outSize)
{
  if (!out || outSize <= 0)
    return;
  if (!std::isfinite(bytesPerSecond) || bytesPerSecond < 0.0)
    bytesPerSecond = 0.0;
  static const char *units[] = {"B/s", "KB/s", "MB/s", "GB/s", "TB/s"};
  double value = bytesPerSecond;
  int unit = 0;
  while (value >= 1024.0 && unit < 4)
  {
    value /= 1024.0;
    ++unit;
  }
  if (unit == 0)
    _snprintf(out, outSize, "%.0f %s", value, units[unit]);
  else if (value < 10.0)
    _snprintf(out, outSize, "%.1f %s", value, units[unit]);
  else
    _snprintf(out, outSize, "%.0f %s", value, units[unit]);
}

inline void FormatPercent(double percent, char *out, int outSize)
{
  if (!out || outSize <= 0)
    return;
  if (!std::isfinite(percent) || percent < 0.0)
    percent = 0.0;
  if (percent > 100.0)
    percent = 100.0;
  _snprintf(out, outSize, "%.0f%%", percent);
}

inline void FormatTemperature(bool available, double celsius, char *out, int outSize)
{
  if (!out || outSize <= 0)
    return;
  if (!available || !std::isfinite(celsius))
  {
    _snprintf(out, outSize, "--");
    return;
  }
  _snprintf(out, outSize, "%.0f C", celsius);
}

inline const char *WeekdayZh(int weekday)
{
  static const char *names[] = {"星期日", "星期一", "星期二", "星期三",
                                "星期四", "星期五", "星期六"};
  return weekday >= 0 && weekday < 7 ? names[weekday] : "";
}

inline const char *WeekdayEn(int weekday)
{
  static const char *names[] = {"Sunday", "Monday", "Tuesday", "Wednesday",
                                "Thursday", "Friday", "Saturday"};
  return weekday >= 0 && weekday < 7 ? names[weekday] : "";
}

inline const char *LunarDayZh(int day)
{
  static const char *names[] = {
      "",     "初一", "初二", "初三", "初四", "初五", "初六", "初七",
      "初八", "初九", "初十", "十一", "十二", "十三", "十四", "十五",
      "十六", "十七", "十八", "十九", "二十", "廿一", "廿二", "廿三",
      "廿四", "廿五", "廿六", "廿七", "廿八", "廿九", "三十"};
  return day >= 1 && day <= 30 ? names[day] : "";
}

inline const char *LunarMonthEn(int month)
{
  static const char *names[] = {
      "", "Primon", "Secundon", "Terton", "Quarton", "Quinton", "Sexon",
      "Septon", "Octavon", "Nonon", "Decimon", "Hiemon", "Sacrion"};
  return month >= 1 && month <= 12 ? names[month] : "";
}

inline void FormatLunarDateEn(int month, int day, bool leap, char *out, int outSize)
{
  if (!out || outSize <= 0)
    return;
  const char *base = LunarMonthEn(month);
  if (!base[0] || day < 1 || day > 30)
  {
    std::snprintf(out, (size_t)outSize, "--");
    return;
  }
  if (!leap)
  {
    std::snprintf(out, (size_t)outSize, "%s %d", base, day);
    return;
  }
  char lower[32] = {};
  std::snprintf(lower, sizeof(lower), "%s", base);
  lower[0] = (char)std::tolower((unsigned char)lower[0]);
  std::snprintf(out, (size_t)outSize, "Inter%s %d", lower, day);
}

inline long long DaysFromCivil(int year, unsigned month, unsigned day)
{
  year -= month <= 2;
  const int era = (year >= 0 ? year : year - 399) / 400;
  const unsigned yearOfEra = (unsigned)(year - era * 400);
  const unsigned dayOfYear =
      (153u * (month + (month > 2 ? (unsigned)-3 : 9u)) + 2u) / 5u + day - 1u;
  const unsigned dayOfEra =
      yearOfEra * 365u + yearOfEra / 4u - yearOfEra / 100u + dayOfYear;
  return (long long)era * 146097LL + (long long)dayOfEra - 719468LL;
}

inline const AlmanacDay *AlmanacForDate(int year, int month, int day)
{
  if (year < kAlmanacStartYear || year > kAlmanacEndYear || month < 1 || month > 12 ||
      day < 1 || day > 31)
    return nullptr;
  const long long index =
      DaysFromCivil(year, (unsigned)month, (unsigned)day) -
      DaysFromCivil(kAlmanacStartYear, 1, 1);
  return index >= 0 && (size_t)index < kAlmanacDayCount ? &kAlmanacDays[index] : nullptr;
}

inline void AppendAlmanacText(char *out, size_t outSize, size_t *used, const char *format,
                              const char *value)
{
  if (!out || !outSize || !used || *used >= outSize)
    return;
  const int written = std::snprintf(out + *used, outSize - *used, format, value);
  if (written > 0)
    *used += std::min((size_t)written, outSize - *used - 1);
}

inline void FormatLunarTaskbarText(int year, int month, int day, const char *baseZh,
                                   const char *baseEn, bool showSolarTerm, bool showYiJi,
                                   char *zhOut, int zhSize, char *enOut, int enSize)
{
  if (!zhOut || zhSize <= 0 || !enOut || enSize <= 0)
    return;
  std::snprintf(zhOut, (size_t)zhSize, "%s", baseZh ? baseZh : "");
  std::snprintf(enOut, (size_t)enSize, "%s", baseEn ? baseEn : "");
  const AlmanacDay *almanac = AlmanacForDate(year, month, day);
  if (!almanac)
    return;
  size_t zhUsed = std::strlen(zhOut);
  size_t enUsed = std::strlen(enOut);
  if (showSolarTerm && almanac->term)
  {
    AppendAlmanacText(zhOut, (size_t)zhSize, &zhUsed, "（%s）",
                      kAlmanacTermsZh[almanac->term]);
    AppendAlmanacText(enOut, (size_t)enSize, &enUsed, " (%s)",
                      kAlmanacTermsEn[almanac->term]);
  }
  if (showYiJi && almanac->yi)
  {
    AppendAlmanacText(zhOut, (size_t)zhSize, &zhUsed, " 宜 %s",
                      kAlmanacActivities[almanac->yi]);
    AppendAlmanacText(enOut, (size_t)enSize, &enUsed, " Yi %s",
                      kAlmanacActivities[almanac->yi]);
  }
  if (showYiJi && almanac->ji)
  {
    AppendAlmanacText(zhOut, (size_t)zhSize, &zhUsed, " 忌 %s",
                      kAlmanacActivities[almanac->ji]);
    AppendAlmanacText(enOut, (size_t)enSize, &enUsed, " Ji %s",
                      kAlmanacActivities[almanac->ji]);
  }
}

} // namespace system_status
} // namespace apex

#endif // APEX_SYSTEM_STATUS_LOGIC_H
