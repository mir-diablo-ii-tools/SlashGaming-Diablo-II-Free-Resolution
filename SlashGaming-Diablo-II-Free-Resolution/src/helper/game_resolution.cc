/**
 * SlashGaming Diablo II Free Resolution
 * Copyright (C) 2019-2024  Mir Drualga
 *
 * This file is part of SlashGaming Diablo II Free Resolution.
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU Affero General Public License as published
 *  by the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU Affero General Public License for more details.
 *
 *  You should have received a copy of the GNU Affero General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *  Additional permissions under GNU Affero General Public License version 3
 *  section 7
 *
 *  If you modify this Program, or any covered work, by linking or combining
 *  it with Diablo II (or a modified version of that game and its
 *  libraries), containing parts covered by the terms of Blizzard End User
 *  License Agreement, the licensors of this Program grant you additional
 *  permission to convey the resulting work. This additional permission is
 *  also extended to any combination of expansions, mods, and remasters of
 *  the game.
 *
 *  If you modify this Program, or any covered work, by linking or combining
 *  it with any Graphics Device Interface (GDI), DirectDraw, Direct3D,
 *  Glide, OpenGL, or Rave wrapper (or modified versions of those
 *  libraries), containing parts not covered by a compatible license, the
 *  licensors of this Program grant you additional permission to convey the
 *  resulting work.
 *
 *  If you modify this Program, or any covered work, by linking or combining
 *  it with any library (or a modified version of that library) that links
 *  to Diablo II (or a modified version of that game and its libraries),
 *  containing parts not covered by a compatible license, the licensors of
 *  this Program grant you additional permission to convey the resulting
 *  work.
 */

#include "game_resolution.hpp"

#include <array>
#include <algorithm>
#include <mutex>
#include <set>
#include <utility>

#include <mdc/error/exit_on_error.hpp>
#include <mdc/wchar_t/filew.h>
#include <sgd2mapi.hpp>
#include "../config.hpp"
#include "../compile_time_switch.hpp"
#include "checksum_hash.h"
#include "ddraw_version.hpp"

namespace sgd2fr {
namespace {

using Ipv4HashResolutionTableEntry = ::std::pair<
    ::std::string_view,
    ::std::vector<::std::tuple<int, int>>
>;

struct Ipv4HashResolutionTableEntryCompareKey {
  constexpr bool operator()(
      const Ipv4HashResolutionTableEntry& entry1,
      const Ipv4HashResolutionTableEntry& entry2
  ) noexcept {
    return entry1.first < entry2.first;
  }

  constexpr bool operator()(
      const Ipv4HashResolutionTableEntry::first_type& key,
      const Ipv4HashResolutionTableEntry& entry
  ) noexcept {
    return key < entry.first;
  }

  constexpr bool operator()(
      const Ipv4HashResolutionTableEntry& entry,
      const Ipv4HashResolutionTableEntry::first_type& key
  ) noexcept {
    return entry.first < key;
  }
};

const std::vector<std::tuple<int, int>>& GetResolutionsFromIpV4(
    std::string_view ipv4_address
) {
  // Warning: This needs to be sorted lexicographically!
  static const Ipv4HashResolutionTableEntry kSortedIpv4ResolutionTable[] = {

      // play.slashdiablo.net
      Ipv4HashResolutionTableEntry(
          "04A1C66D539703687E165507DB619EAE38C8640A",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700)
          }),

      // Diablo 2 Revenge
      Ipv4HashResolutionTableEntry(
          "0FD346A24DE0A3B4BF318306EEB5FB49F78D72A6",
          {
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720),
              std::make_tuple(1600, 900),
          }),

      // Gembee's ChL Server
      Ipv4HashResolutionTableEntry(
          "1975979FD08FB91DD0773ABFD6E24134D44D5D7A",
          {
              std::make_tuple(1024, 768),
              std::make_tuple(1068, 600),
          }),

      // MXL Ultimative Challenge
      Ipv4HashResolutionTableEntry(
          "1A76FC3AA22DB2C650596C6B71DBCF78895FE551",
          {
              kResolution800x600,
              std::make_tuple(1024, 768)
          }),

      // Diablo II: Hellforged
      Ipv4HashResolutionTableEntry(
          "1CE8FFADA44ED90EDADAF50604951422092E78A1",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }),

      // timer's server (old)
      Ipv4HashResolutionTableEntry(
          "1EF04EB4585C6521BDD6F644D0AB3D2020EC4600",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
          }
      ),

      // ptr.diablo09.com (old)
      Ipv4HashResolutionTableEntry(
          "22A3E5D23BD68EED6A8163EB1F17F0A74EA3D119",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }),

      // cham's server (D2Infinite)
      Ipv4HashResolutionTableEntry(
          "24C90D068A9D7F21009B608931FA20DFE4D3A198",
          {
            kResolution640x480,
            kResolution800x600,
            std::make_tuple(856, 480),
            std::make_tuple(1068, 600)
          }),

      // Dolphin's Anonymous Server
      Ipv4HashResolutionTableEntry(
          "3AA9856CCC0A0D9C49F95A0D2CFDED90559FB3A2",
          {
            kResolution800x600,
            std::make_tuple(1068, 600),
            std::make_tuple(1280, 720),
          }),

      // Rebirth D2
      Ipv4HashResolutionTableEntry(
          "3F37A6BE5E02055D3E57D45353338FFD0EFA58BC",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1024, 768),
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 768)
          }
      ),

      // timer's server
      Ipv4HashResolutionTableEntry(
          "44EBC5EE6B0C2D5474233AD3370161FA5CFE560D",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
          }
      ),

      // Inhuman's Eastern Sun Realm 1.0
      Ipv4HashResolutionTableEntry(
          "4516E80DA61F1731C82DDFCFBF326D4E7A64522A",
          {
              std::make_tuple(1280, 720),
          }),

      // EBN (Rexxar aka xHuman's server)
      Ipv4HashResolutionTableEntry(
          "47205E3D000D141062BB5226F12D16AF74791D87",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
          }),

      // Diablo II Evolution
      Ipv4HashResolutionTableEntry(
          "4A0C205D82F5A1089606505350B5096829E9182C",
          {
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720),
          }),

      // Vahsify's "The Fury Within 1.02"
      Ipv4HashResolutionTableEntry(
          "4B3B6D3727A0004E04DFF49E41D497C001C7DFCF",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
          }),

      // ptr.diablo09.com
      Ipv4HashResolutionTableEntry(
          "4FEE7F8C74CB7EC0096D8653ED9D964EBEBBBDA2",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }),

      // 2nd Dubai Server
      Ipv4HashResolutionTableEntry(
          "52DE5E29192A579C5FC93EDB18C706670E67C87C",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700)
          }),

      // HiddenGamers Diablo (Chile server; 2nd server)
      Ipv4HashResolutionTableEntry(
          "5768EBE8806F5B57E104A4700F07523B4AEA0C13",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1366, 768)
          }),

      // Mayhem's Anonymous PVP server
      Ipv4HashResolutionTableEntry(
        "58F90080593D201404766467C60FA670A8E79C5E",
        {
            kResolution640x480,
            kResolution800x600,
            std::make_tuple(1068, 600),
        }),

      // Tetsuya's server
      Ipv4HashResolutionTableEntry(
          "59E3C8469A329302A8413F683C8820A2E05F4E0F",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }),

      // Icehammer's D2 Blacksoul server
      Ipv4HashResolutionTableEntry(
          "5B4EA6EE710FE4BA285827701686C7107FE3925E",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(720, 480),
              std::make_tuple(1024, 768),
              std::make_tuple(1280, 720),
              std::make_tuple(1280, 768),
              std::make_tuple(1360, 768),
              std::make_tuple(1366, 768),
              std::make_tuple(1600, 900),
              std::make_tuple(1920, 1080),
          }),

      // D2 DarkSide Beta
      Ipv4HashResolutionTableEntry(
          "5B6F28CAC42678962FCBC36A1FB30F6A6A0B5C16",
          {
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720)
          }),

      // fernandosys's D2PRIME server
      Ipv4HashResolutionTableEntry(
          "5DD4ACF428B3176B8593A48B0E17F17B2EF6EBEB",
          {
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720),
          }),

      // LatinBattle
      Ipv4HashResolutionTableEntry(
          "5FCF44DD3523B4C23E6B5E0E380C4D1FACFB58C1",
          {
              kResolution800x600,
              std::make_tuple(1068, 600),
          }),

      // Inhuman's Auratum Server
      Ipv4HashResolutionTableEntry(
          "60D86513ED30B757E7294A8C3B09E57DC229267E",
          {
              std::make_tuple(1280, 720),
          }),

      // HiddenGamers Diablo (Chile server)
      Ipv4HashResolutionTableEntry(
          "636C332D8DBCE3F043264AF6D7ED01FA2D0330A1",
          {
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1366, 768)
          }),

      // Firesnake's ESR
      Ipv4HashResolutionTableEntry(
          "70C115B399B78827EEA39A045129771230C28F36",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1024, 768),
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720),
          }),

      // Casual Nostalgia
      Ipv4HashResolutionTableEntry(
          "7233C41BD36281AD8D0251D74F5E84984F35AC3E",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1024, 768),
              std::make_tuple(1068, 600)
          }),

      // D2 Fan Club (D2FC)
      Ipv4HashResolutionTableEntry(
          "723C49D377EE3B9D65EBF499D99E094766F59999",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720)
          }),

      // D2infinitum
      Ipv4HashResolutionTableEntry(
          "746F9216D84745B78A9777E3A8FC27B20A1C8C51",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
          }),

      // SB Server
      Ipv4HashResolutionTableEntry(
          "76A47591C971AE6C6D3E2DD59C92C18801FE9D67",
          {
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700)
          }),

      // RayveeN's Test Server
      Ipv4HashResolutionTableEntry(
          "7752B1B3F1267472F0AB21ACD88FF13B0C699F8B",
          {
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720),
              std::make_tuple(1600, 900),
          }),

      // D2 DarkSide
      Ipv4HashResolutionTableEntry(
          "7D3B481E1DBE4637A95A47A9AEEC691154BADB51",
          {
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720)
          }),

      // NOWD / NWD' Server
      Ipv4HashResolutionTableEntry(
          "7F7B25A85B919A761910532BBE0520BF8A384C03",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700)
          }),

      // Firesnake's ESR (beta)
      Ipv4HashResolutionTableEntry(
          "830C87608053315439D453BC28B75EE7B4DA73C9",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1024, 768),
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720),
          }),

      // SlashDiablo PTR
      Ipv4HashResolutionTableEntry(
          "89A5CCAECFD137BB7963C2A7524CFDBF9950D617",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700)
          }),

      // EBN Test Realm (Rexxar aka xHuman's server)
      Ipv4HashResolutionTableEntry(
          "8AF6588C8C24A2B5AF43B10A60FF4AA1B977BA3C",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
          }),

      // ip.d2lod.net
      Ipv4HashResolutionTableEntry(
          "8FD8A2923B012C29A1427B3972B16752AFB8FF0F",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1024, 768),
              std::make_tuple(1068, 600)
          }
      ),

      // Yoti's Server
      Ipv4HashResolutionTableEntry(
          "98517D145A8BE48CE48350F4D02C2CDEF59A16E4",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700),
              std::make_tuple(1600, 900),
          }),

      // realm.diablo09.com
      Ipv4HashResolutionTableEntry(
          "9A2517D7A8CC25A05F76C263DB923725157CC275",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }
      ),

      // HIDDENDIABLO
      Ipv4HashResolutionTableEntry(
          "9C9D1D42770DACA45BB0082E590A5C96C0E71034",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1344, 700)
          }),

      // Ph4nt0m's Go Server
      Ipv4HashResolutionTableEntry(
          "A04FE186EB662147E80B28EFFA1B14F8DC51DA00",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1344, 700)
          }),

      // MykoticTTV's Kotic Server
      Ipv4HashResolutionTableEntry(
          "A44FB5941768698394C98AD115B7EB647A2AF357",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1280, 720)
          }),

      // Project Diablo 2
      Ipv4HashResolutionTableEntry(
          "AB3C21D075AFC5B3A07EEF579576454D89C998E4",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }
      ),

      // ZombiesRUs
      Ipv4HashResolutionTableEntry(
          "B0DE98F5C01859485AD9DE0902AC929AAE8FFEA4",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }
      ),

      // Diablo2Online
      Ipv4HashResolutionTableEntry(
          "B754F27105498EACFAFE10B5B4C48C2C572B64F1",
          {
              kResolution640x480,
              kResolution800x600,
              // Do not add 856x480, by WOLF's request
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720)
          }),

      // Malcolm's Server
      Ipv4HashResolutionTableEntry(
          "BD7A3A40D689B0AC49DC80326EE6BEF9519786A2",
          {
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1280, 720),
              std::make_tuple(1366, 768)
          }),

      // HIVE Server
      Ipv4HashResolutionTableEntry(
          "C31DCEE6FEFA07F9FE481399FE75F6FDF84B9CB6",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(960, 540),
          }),

      // Test Resurgence Server
      Ipv4HashResolutionTableEntry(
          "CE9991D3BFF0109B0104F6CA330D7A5EF9E74CEB",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }),

      // Ale's Server (Argentina D2Revenge server)
      Ipv4HashResolutionTableEntry(
          "E12BBD00430787CC1F2D6A665759AB5CC75A7C20",
          {
              kResolution800x600,
              std::make_tuple(1068, 600),
          }),

      // evnt.slashdiablo.net
      Ipv4HashResolutionTableEntry(
          "E1625F180F649ED2E4C98B4210012B6C52D9361F",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }
      ),

      // Discordian's server (DiscoNet)
      Ipv4HashResolutionTableEntry(
          "E16DA1F824A5655871EC3C1C40F04121F61E6565",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1024, 640),
              std::make_tuple(1120, 630)
          }),

      // Dubai Server
      Ipv4HashResolutionTableEntry(
          "E78BE550A4AC9575E11E01F71F038795754F8F97",
          {
              std::make_tuple(1344, 700)
          }),

      // 4th Dubai server
      Ipv4HashResolutionTableEntry(
          "E9D03E6261BAFF701363F76A94DBBE49FEB56D9F",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700)
          }),

      // evnt.slashdiablo.net (old)
      Ipv4HashResolutionTableEntry(
          "F067533C94707F1DE2DBB0AFA1334F8EBE276450",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600)
          }
      ),

      // 3rd Dubai server
      Ipv4HashResolutionTableEntry(
          "F8CB98102FBE9E6FD64D3FDFF2B99AB2ABC05B48",
          {
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(1068, 600),
              std::make_tuple(1344, 700)
          }),

      // 1.09 DiabloFans
      Ipv4HashResolutionTableEntry(
          "FCCB6017F496BD14AB7281E963E969D94C176568",
          {
              kResolution800x600,
              std::make_tuple(1024, 768),
              std::make_tuple(1244, 700),
          }
      ),

      // Reborn
      Ipv4HashResolutionTableEntry(
          "FD406333EA5893F653CA03E284E3A8C76D478690",
          {
              //640 x 480, 800 x 600, 856 x 480, and 1068 x 600
              kResolution640x480,
              kResolution800x600,
              std::make_tuple(856, 480),
              std::make_tuple(1068, 600),
          }),
  };

  enum {
    kSortedIpv4ResolutionTableCount =
        sizeof(kSortedIpv4ResolutionTable)
            / sizeof(kSortedIpv4ResolutionTable[0])
  };

  static const std::vector default_resolutions = {
      kResolution640x480,
      kResolution800x600
  };

  char sha1_str[Sha1_kLength + 1];
  Sha1_GenerateHash(sha1_str, ipv4_address.data(), ipv4_address.length());

  const Ipv4HashResolutionTableEntry* table_begin =
      &kSortedIpv4ResolutionTable[0];
  const Ipv4HashResolutionTableEntry* table_end =
      &kSortedIpv4ResolutionTable[kSortedIpv4ResolutionTableCount];
  ::std::pair search_range = ::std::equal_range(
      table_begin,
      table_end,
      sha1_str,
      Ipv4HashResolutionTableEntryCompareKey()
  );

  if (search_range.first == table_end
      || search_range.first == search_range.second) {
    return default_resolutions;
  }

  return search_range.first->second;
}

bool IsPrivateNetworkIpv4(std::string_view ipv4_address)  {
  static constexpr std::string_view kAllowedIpv4Prefixes[] = {
    // 10.X.X.X
    "10.",
    // 192.168.X.X
    "192.168.",
    // 172.[16, 31].X.X
    "172.16.",
    "172.17.",
    "172.18.",
    "172.19.",
    "172.20.",
    "172.21.",
    "172.22.",
    "172.23.",
    "172.24.",
    "172.25.",
    "172.26.",
    "172.27.",
    "172.28.",
    "172.29.",
    "172.30.",
    "172.31.",
  };

  for (auto allowed_ipv4_prefix : kAllowedIpv4Prefixes) {
    if (ipv4_address.starts_with(allowed_ipv4_prefix)) {
      return true;
    }
  }

  return false;
}

const std::vector<std::tuple<int, int>>& SelectLocalOrOnlineResolutions() {

  if (d2::d2client::GetGameType() == ::d2::ClientGameType::kBattleNetJoin) {
    const char* server_address = d2::bnclient::GetGatewayIpV4Address();
    if (!IsPrivateNetworkIpv4(server_address)) {
      return GetResolutionsFromIpV4(server_address);
    }
  }

  return config::GetIngameResolutions();
}

const std::set<std::tuple<int, int>>& GetStandardResolutions() {
  static std::once_flag init_once_flag;
  static std::set<std::tuple<int, int>> standard_resolutions;

  std::call_once(
      init_once_flag,
      [=] () {
        DEVMODEW dev_mode;
        dev_mode.dmSize = sizeof(dev_mode);

        for (DWORD i = 0; EnumDisplaySettingsW(nullptr, i, &dev_mode); i += 1) {
            standard_resolutions.insert(
                std::make_tuple(
                    static_cast<int>(dev_mode.dmPelsWidth),
                    static_cast<int>(dev_mode.dmPelsHeight)
                )
            );
        }
      }
  );

  return standard_resolutions;
}

const std::vector<std::tuple<int, int>>& GetNonCrashingIngameResolutions() {
  static std::mutex check_mutex;
  static std::unique_ptr init_once_flag = std::make_unique<std::once_flag>();
  static ::d2::ClientGameType selected_game_type =
      ::d2::d2client::GetGameType();
  static std::vector<std::tuple<int, int>> non_crashing_ingame_resolutions;
  static ::std::string gateway_ipv4_address;

  std::lock_guard lock(check_mutex);

  if (selected_game_type != ::d2::d2client::GetGameType()
      || gateway_ipv4_address != ::d2::bnclient::GetGatewayIpV4Address()) {
    init_once_flag = std::make_unique<std::once_flag>();
  }

  std::call_once(
      *init_once_flag,
      [&] () {
        ::d2::VideoMode current_video_mode = ::d2::d2gfx::GetVideoMode();
        const std::vector<std::tuple<int, int>>& selected_ingame_resolutions =
            SelectLocalOrOnlineResolutions();

        non_crashing_ingame_resolutions.clear();

        if (current_video_mode == ::d2::VideoMode::kDirect3D
            || (current_video_mode == ::d2::VideoMode::kDirectDraw
                && ddraw_version::GetRunning() != DDrawVersion::kCnC
                && ddraw_version::GetRunning() != DDrawVersion::kD2gl)) {
          std::copy_if(
              selected_ingame_resolutions.cbegin(),
              selected_ingame_resolutions.cend(),
              std::back_inserter(non_crashing_ingame_resolutions),
              &IsStandardResolution
          );
        } else {
          non_crashing_ingame_resolutions = selected_ingame_resolutions;
        }

        selected_game_type = ::d2::d2client::GetGameType();
        gateway_ipv4_address = ::d2::bnclient::GetGatewayIpV4Address();
      }
  );

  return non_crashing_ingame_resolutions;
}

} // namespace

std::size_t GetMinConfigResolutionId() {
  return GetNonCrashingIngameResolutions().at(0) == kResolution640x480
      ? 0
      : 1;
}

std::size_t GetMaxConfigResolutionId() {
  return GetNumIngameResolutions() + GetMinConfigResolutionId();
}

std::size_t GetMinIngameResolutionId() {
  return GetNonCrashingIngameResolutions().at(0) == kResolution640x480
      ? 0
      : 2;
}

std::size_t GetMaxIngameResolutionId() {
  return GetNumIngameResolutions() + GetMinIngameResolutionId();
}

std::size_t GetNumIngameResolutions() {
  return GetNonCrashingIngameResolutions().size();
}

std::tuple<int, int> GetIngameResolutionFromId(std::size_t id) {
  if (id == 0) {
    return kResolution640x480;
  } else if (id == 1) {
    return config::GetMainMenuResolution();
  }

  const auto& ingame_resolutions = GetNonCrashingIngameResolutions();

  std::size_t ingame_resolution_index = (GetMinIngameResolutionId() == 0)
      ? id - 1
      : id - 2;

  return ingame_resolutions.at(ingame_resolution_index);
}

bool IsStandardResolution(const std::tuple<int, int>& width_and_height) {
  return GetStandardResolutions().contains(width_and_height);
}

::std::tuple<int, int> GetVideoModeDisplayResolution() {
  ::d2::VideoMode running_video_mode = ::d2::d2gfx::GetVideoMode();

  switch (running_video_mode) {
    case ::d2::VideoMode::kGdi: {
      return ::std::make_tuple(
          ::d2::d2gdi::GetBitBlockWidth(),
          ::d2::d2gdi::GetBitBlockHeight()
      );
    }

    case ::d2::VideoMode::kDirectDraw: {
      return ::std::make_tuple(
          ::d2::d2ddraw::GetDisplayWidth(),
          ::d2::d2ddraw::GetDisplayHeight()
      );
    }

    case ::d2::VideoMode::kGlide: {
      return ::std::make_tuple(
          ::d2::d2glide::GetDisplayWidth(),
          ::d2::d2glide::GetDisplayHeight()
      );
    }

    case ::d2::VideoMode::kDirect3D: {
      return ::std::make_tuple(
          ::d2::d2direct3d::GetDisplayWidth(),
          ::d2::d2direct3d::GetDisplayHeight()
      );
    }

    default: {
      ::mdc::error::ExitOnConstantMappingError(
          __FILEW__,
          __LINE__,
          static_cast<int>(running_video_mode)
      );

      return ::std::make_tuple(0, 0);
    }
  }
}

unsigned int GetSourceInventoryArrangeMode() {
  static constexpr unsigned int kDefaultSourceInventoryArrangeMode =
      (kIsSourceInventoryArrange800)
          ? 1
          : 0;

  unsigned int resolution_mode = ::d2::d2gfx::GetResolutionMode();

  ::std::tuple<int, int> current_resolution = GetIngameResolutionFromId(
      resolution_mode
  );

  if (current_resolution == kResolution640x480) {
    return 0;
  } else if (current_resolution == kResolution800x600) {
    return 1;
  } else {
    return kDefaultSourceInventoryArrangeMode;
  }
}

const ::std::tuple<int, int>& GetSourceInventoryArrangeResolution() {
  unsigned int resolution_mode = ::d2::d2gfx::GetResolutionMode();

  ::std::tuple<int, int> current_resolution = GetIngameResolutionFromId(
      resolution_mode
  );

  if (current_resolution == kResolution640x480) {
    return kResolution640x480;
  } else if (current_resolution == kResolution800x600) {
    return kResolution800x600;
  }

  if constexpr (kIsSourceInventoryArrange800) {
    return kResolution800x600;
  } else {
    return kResolution640x480;
  }
}

} // namespace sgd2fr
