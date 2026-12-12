/*
    This file is part of libdjinterop.

    libdjinterop is free software: you can redistribute it and/or modify
    it under the terms of the GNU Lesser General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    libdjinterop is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU Lesser General Public License for more details.

    You should have received a copy of the GNU Lesser General Public License
    along with libdjinterop.  If not, see <http://www.gnu.org/licenses/>.
 */
#include <djinterop/database.hpp>

#define BOOST_TEST_MODULE database_reference_test
#include <boost/test/data/test_case.hpp>
#include <boost/test/included/unit_test.hpp>

#include <filesystem>
#include <fstream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

#include <djinterop/engine/engine.hpp>
#include <djinterop/exceptions.hpp>

#include "../temporary_directory.hpp"

#define STRINGIFY(x) STRINGIFY_(x)
#define STRINGIFY_(x) #x

namespace utf = boost::unit_test;
namespace e = djinterop::engine;

namespace
{
const std::vector<std::string> ref_script_dirs{
    "/ref/engine/sc5000/firmware-1.0.3",
    "/ref/engine/ep/ep-1.1.1",
    "/ref/engine/sc5000/firmware-1.2.0",
    "/ref/engine/sc5000/firmware-1.2.2",
    "/ref/engine/ep/ep-1.2.2",
    "/ref/engine/sc5000/firmware-1.3.1",
    "/ref/engine/sc5000/firmware-1.4.0",
    "/ref/engine/sc5000/firmware-1.5.1",
    "/ref/engine/ep/ep-1.5.1",
    "/ref/engine/sc5000/firmware-1.5.2",
    "/ref/engine/ep/ep-1.6.0",
    "/ref/engine/sc5000/firmware-1.6.0",
    "/ref/engine/ep/ep-1.6.1",
    "/ref/engine/sc5000/firmware-1.6.1",
    "/ref/engine/sc5000/firmware-1.6.2",
    "/ref/engine/desktop/desktop-2.0.0",
    "/ref/engine/sc5000/firmware-2.0.0",
    "/ref/engine/desktop/desktop-2.0.1",
    "/ref/engine/sc5000/firmware-2.0.1",
    "/ref/engine/desktop/desktop-2.0.2",
    "/ref/engine/sc5000/firmware-2.0.2",
    "/ref/engine/desktop/desktop-2.1.0",
    "/ref/engine/sc5000/firmware-2.1.0",
    "/ref/engine/sc5000/firmware-2.1.1",
    "/ref/engine/sc5000/firmware-2.1.2",
    "/ref/engine/desktop/desktop-2.2.0",
    "/ref/engine/sc5000/firmware-2.2.0",
    "/ref/engine/desktop/desktop-2.2.1",
    "/ref/engine/sc5000/firmware-2.2.1",
    "/ref/engine/desktop/desktop-2.2.2",
    "/ref/engine/sc5000/firmware-2.2.2",
    "/ref/engine/desktop/desktop-2.3.0",
    "/ref/engine/sc5000/firmware-2.3.0",
    "/ref/engine/desktop/desktop-2.3.1",
    "/ref/engine/sc5000/firmware-2.3.1",
    "/ref/engine/desktop/desktop-2.3.2",
    "/ref/engine/sc5000/firmware-2.3.2",
    "/ref/engine/desktop/desktop-2.4.0",
    "/ref/engine/sc5000/firmware-2.4.0",
    "/ref/engine/desktop/desktop-3.0.0",
    "/ref/engine/sc5000/firmware-3.0.0",
    "/ref/engine/desktop/desktop-3.0.1",
    "/ref/engine/sc5000/firmware-3.0.1",
    "/ref/engine/desktop/desktop-3.1.0",
    "/ref/engine/sc5000/firmware-3.1.0",
    "/ref/engine/desktop/desktop-3.1.1",
    "/ref/engine/sc5000/firmware-3.1.1",
    "/ref/engine/desktop/desktop-3.2.0",
    "/ref/engine/sc5000/firmware-3.2.0",
    "/ref/engine/desktop/desktop-3.3.0",
    "/ref/engine/sc5000/firmware-3.3.0",
    "/ref/engine/sc5000/firmware-3.4.0",
    "/ref/engine/desktop/desktop-4.0.0",
    "/ref/engine/sc5000/firmware-4.0.0",
    "/ref/engine/desktop/desktop-4.0.1",
    "/ref/engine/sc5000/firmware-4.0.1",
    "/ref/engine/desktop/desktop-4.1.0",
    "/ref/engine/sc5000/firmware-4.1.0",
    "/ref/engine/desktop/desktop-4.2.0",
    "/ref/engine/sc5000/firmware-4.2.0",
    "/ref/engine/desktop/desktop-4.2.1",
    "/ref/engine/desktop/desktop-4.3.0",
    "/ref/engine/sc5000/firmware-4.3.0",
    "/ref/engine/sc5000/firmware-4.3.1",
    "/ref/engine/sc5000/firmware-4.3.2",
    "/ref/engine/desktop/desktop-4.3.4",
    "/ref/engine/sc5000/firmware-4.3.4",
    "/ref/engine/desktop/desktop-4.5.0",
    "/ref/engine/desktop/desktop-5.0.0",
    "/ref/engine/sc5000/firmware-5.0.0",
    "/ref/engine/sc5000/firmware-5.0.1",
    "/ref/engine/prime-go-plus/firmware-5.4.0",
};
}  // anonymous namespace


BOOST_TEST_DECORATOR(* utf::description(
    "database::verify() with 'reference scripts' for all supported versions"))
BOOST_DATA_TEST_CASE(
    verify__reference_scripts__no_throw, ref_script_dirs, ref_script_dir)
{
    // Note separate scope to ensure no locks are held on the temporary dir.
    temporary_directory tmp_loc;

    {
        // Arrange
        auto script_path = std::string{STRINGIFY(TESTDATA_DIR) "/"} +
                           ref_script_dir;

        BOOST_TEST_CHECKPOINT("(" << ref_script_dir << ") Creating DB...");
        auto db =
            e::create_database_from_scripts(tmp_loc.temp_dir, script_path);

        // Act
        BOOST_TEST_CHECKPOINT("(" << ref_script_dir << ") Verifying DB...");
        db.verify();

        // Assert
        BOOST_CHECK_EQUAL(db.directory(), tmp_loc.temp_dir);
    }
}

namespace
{
struct detected_version
{
    std::string ref_script_dir;
    std::string version_name;
};

std::ostream& operator<<(std::ostream& os, const detected_version& v)
{
    return os << v.ref_script_dir << " -> " << v.version_name;
}

const std::vector<detected_version> detected_versions{
    {"/ref/engine/sc5000/firmware-5.0.1", "3.0.2"},
    {"/ref/engine/prime-go-plus/firmware-5.4.0", "3.0.3"},
};
}  // anonymous namespace

BOOST_TEST_DECORATOR(*utf::description(
    "create_database_from_scripts() detects the schema of 3.0.x scripts"))
BOOST_DATA_TEST_CASE(
    create_database_from_scripts__v3_scripts__detects_schema, detected_versions,
    expected)
{
    // Note separate scope to ensure no locks are held on the temporary dir.
    temporary_directory tmp_loc;

    {
        // Arrange
        auto script_path =
            std::string{STRINGIFY(TESTDATA_DIR) "/"} + expected.ref_script_dir;

        // Act
        auto db =
            e::create_database_from_scripts(tmp_loc.temp_dir, script_path);

        // Assert
        BOOST_CHECK_EQUAL(db.version_name(), expected.version_name);
    }
}

namespace
{
const std::string engine_5_4_0_m_db_sql =
    std::string{STRINGIFY(TESTDATA_DIR)} +
    "/ref/engine/prime-go-plus/firmware-5.4.0/Database2/m.db.sql";

/// A change to the statement in the Engine DJ 5.4.0 reference script that
/// creates the OfflineStreamingMetadata table.  Every occurrence of `from` in
/// that statement is replaced with `to`, and `from` must occur at least once.
/// If `remove` is set, the statement is removed instead.
struct script_edit
{
    std::string description;
    std::string from;
    std::string to;
    bool remove = false;
};

std::ostream& operator<<(std::ostream& os, const script_edit& edit)
{
    return os << edit.description;
}

/// Replace every occurrence of `from` in `text` with `to`.  `from` must occur
/// at least once.
void replace_all(
    std::string& text, const std::string& from, const std::string& to)
{
    auto replacements = 0;
    for (auto pos = text.find(from); pos != std::string::npos;
         pos = text.find(from, pos + to.size()))
    {
        text.replace(pos, from.size(), to);
        ++replacements;
    }
    BOOST_REQUIRE_GT(replacements, 0);
}

std::string read_engine_5_4_0_script()
{
    std::ifstream in{engine_5_4_0_m_db_sql, std::ios::binary};
    BOOST_REQUIRE(in);
    std::stringstream buffer;
    buffer << in.rdbuf();
    return buffer.str();
}

/// Apply an edit to the statement that creates OfflineStreamingMetadata.
void edit_offline_streaming_metadata(std::string& sql, const script_edit& edit)
{
    // The statement sits on a line of its own in the script.
    auto begin = sql.find("CREATE TABLE OfflineStreamingMetadata (");
    BOOST_REQUIRE(begin != std::string::npos);
    auto end = sql.find('\n', begin);
    BOOST_REQUIRE(end != std::string::npos);
    auto statement = sql.substr(begin, end - begin);

    if (edit.remove)
        statement.clear();
    else if (!edit.from.empty())
        replace_all(statement, edit.from, edit.to);

    sql.replace(begin, end - begin, statement);
}

/// Write `sql` as the m.db script of a v2/v3 reference script directory.
void write_script(
    const std::filesystem::path& script_dir, const std::string& sql)
{
    std::filesystem::create_directories(script_dir / "Database2");
    std::ofstream out{script_dir / "Database2" / "m.db.sql", std::ios::binary};
    out << sql;
    out.close();
    BOOST_REQUIRE(out);
}

const std::vector<script_edit> broken_offline_streaming_metadata_edits{
    {"table missing", "", "", true},
    {"column missing", "\taudioMode TEXT,  ", ""},
    {"column has the wrong type", "audioMode TEXT", "audioMode INTEGER"},
    {"extra column", "\taudioMode TEXT,  ",
     "\taudioMode TEXT,  \textraColumn TEXT,  "},
    {"wrong primary key", "trackId INTEGER PRIMARY KEY", "trackId INTEGER"},
};
}  // anonymous namespace

BOOST_TEST_DECORATOR(*utf::description(
    "database::verify() accepts an unedited copy of the 5.4.0 script, which "
    "shows that the copies made by the tests below are loadable"))
BOOST_AUTO_TEST_CASE(verify__engine_5_4_0_script_copy__no_throw)
{
    // Note separate scope to ensure no locks are held on the temporary dirs.
    temporary_directory script_loc;
    temporary_directory tmp_loc;

    {
        // Arrange
        write_script(script_loc.temp_dir, read_engine_5_4_0_script());
        auto db = e::create_database_from_scripts(
            tmp_loc.temp_dir, script_loc.temp_dir);
        BOOST_REQUIRE_EQUAL(db.version_name(), "3.0.3");

        // Act/Assert
        db.verify();
    }
}

BOOST_TEST_DECORATOR(*utf::description(
    "database::verify() rejects a 3.0.3 library whose OfflineStreamingMetadata "
    "table is missing or differs from the one Engine DJ 5.4.0 creates"))
BOOST_DATA_TEST_CASE(
    verify__broken_offline_streaming_metadata__throws,
    broken_offline_streaming_metadata_edits, edit)
{
    // Note separate scope to ensure no locks are held on the temporary dirs.
    temporary_directory script_loc;
    temporary_directory tmp_loc;

    {
        // Arrange
        auto sql = read_engine_5_4_0_script();
        edit_offline_streaming_metadata(sql, edit);
        write_script(script_loc.temp_dir, sql);
        auto db = e::create_database_from_scripts(
            tmp_loc.temp_dir, script_loc.temp_dir);
        BOOST_REQUIRE_EQUAL(db.version_name(), "3.0.3");

        // Act/Assert
        BOOST_CHECK_THROW(db.verify(), djinterop::database_inconsistency);
    }
}

BOOST_TEST_DECORATOR(*utf::description(
    "create_database_from_scripts() rejects schema 3.0.4, which is not known"))
BOOST_AUTO_TEST_CASE(create_database_from_scripts__schema_3_0_4__throws)
{
    // Note separate scope to ensure no locks are held on the temporary dirs.
    temporary_directory script_loc;
    temporary_directory tmp_loc;

    {
        // Arrange
        auto sql = read_engine_5_4_0_script();
        // The Information row is the only place where "',3,0,3," occurs.
        replace_all(sql, "',3,0,3,", "',3,0,4,");
        write_script(script_loc.temp_dir, sql);

        // Act/Assert
        BOOST_CHECK_THROW(
            e::create_database_from_scripts(
                tmp_loc.temp_dir, script_loc.temp_dir),
            djinterop::unsupported_database);
    }
}
