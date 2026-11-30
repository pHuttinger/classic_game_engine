//////////////////////////////////////////////////////
// Copyright (C) P.Huttinger 2026 - CGE game engine //
//////////////////////////////////////////////////////

#include "../../Inc/FileSystem/IniFile.h"

namespace cge::filesystem
{
TResult CIniFile::Read(const std::filesystem::path& filename)
{
  std::ifstream file(filename);
  if (!file.is_open())
  {
    return TResult::Error("Failed to open file: " + filename.string());
  }

  TIniFileSection* pCurrentSection = InitNirvanaSection();
  std::string line;
  while (!file.eof())
  {
    std::getline(file, line);
    ParseLine(line, pCurrentSection);
  }

  return TResult::Okay();
}

std::string CIniFile::GetStringValue(const std::string& key, const std::string& section)
{
  if (m_sections.find(section) != m_sections.end())
  {
    TIniFileSection& s = m_sections[section];
    if (s.m_entries.find(key) != s.m_entries.end())
    {
      return s.m_entries[key];
    }
  }
  return "";
}

TIniFileSection* CIniFile::InitNirvanaSection()
{
  m_sections[""] = TIniFileSection();
  return &m_sections[""];
}

int64_t CIniFile::GetIntValue(const std::string& key, const std::string& section)
{
  auto value = GetStringValue(key, section);
  if (!value.empty())
  {
    try
    {
      return std::stoll(value);
    }
    catch (const std::exception&)
    {
      return -1LL;
    }
  }
  return 0LL;
}

bool CIniFile::GetBoolValue(const std::string& key, const std::string& section)
{
  auto value = GetStringValue(key, section);
  if (!value.empty())
  {
    return value == "true" || value == "1";
  }
  return false;
}

void CIniFile::ParseLine(const std::string& line, TIniFileSection*& pCurrentSection)
{
  std::string trimmedLine = Trim(line);
  if (IsCommentOrEmpty(trimmedLine))
  {
    return;
  }

  if (IsSectionHeader(trimmedLine))
  {
    std::string sectionName = trimmedLine.substr(1, trimmedLine.size() - 2);
    pCurrentSection = &m_sections[sectionName];
    return;
  }

  size_t equalPos = trimmedLine.find('=');
  if (equalPos != std::string::npos)
  {
    std::string key = trimmedLine.substr(0, equalPos);
    std::string value = trimmedLine.substr(equalPos + 1);
    pCurrentSection->m_entries[Trim(key)] = Trim(value);
  }
}

std::string CIniFile::Trim(const std::string& line) const
{
  std::string trimmedLine = line;
  trimmedLine.erase(trimmedLine.begin(), std::find_if(trimmedLine.begin(), trimmedLine.end(), [](unsigned char ch) { return !std::isspace(ch); }));
  trimmedLine.erase(std::find_if(trimmedLine.rbegin(), trimmedLine.rend(), [](unsigned char ch) { return !std::isspace(ch); }).base(), trimmedLine.end());
  return trimmedLine;
}

bool CIniFile::IsCommentOrEmpty(const std::string& line) const
{
  return line.empty() || line[0] == ';' || line[0] == '#';
}

bool CIniFile::IsSectionHeader(const std::string& line) const
{
  return line.front() == '[' && line.back() == ']';
}
}