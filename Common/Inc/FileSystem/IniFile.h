//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#pragma once

#include "../Common.h"

namespace cge::filesystem
{
//----------------------------------------------------
// CIniFile
//----------------------------------------------------
struct TIniFileSection
{
  std::unordered_map<std::string, std::string> m_entries;
};

//----------------------------------------------------
// CIniFile
//----------------------------------------------------
class CIniFile final
{
public:

  TResult Read(const std::filesystem::path& filename);

  std::string GetStringValue(const std::string& key, const std::string& section = "");
  int64_t GetIntValue(const std::string& key, const std::string& section = "");
  bool GetBoolValue(const std::string& key, const std::string& section = "");

private:

  TIniFileSection* InitNirvanaSection();
  void ParseLine(const std::string& line, TIniFileSection*& pCurrentSection);
  std::string Trim(const std::string& line) const;
  bool IsCommentOrEmpty(const std::string& line) const;
  bool IsSectionHeader(const std::string& line) const;

  std::unordered_map<std::string, TIniFileSection> m_sections;
};
}
