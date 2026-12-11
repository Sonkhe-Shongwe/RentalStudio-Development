#ifndef RENTAL_STUDIO_PROCESS_TEST_HARNESS_H
#define RENTAL_STUDIO_PROCESS_TEST_HARNESS_H

#include <optional>
class QCommandLineParser;
class QString;
class QByteArray;

// Return an exit code for completed parent runs or rejected child fixtures.
// A validated child (or ordinary launch) returns nullopt to continue startup.
std::optional<int> prepareP6ProcessTests(
    const QCommandLineParser &parser,
    const QString &vehicles, const QString &rentals,
    const QByteArray &beforeVehicles, const QByteArray &beforeRentals,
    const QByteArray &vehicleHash, const QByteArray &rentalHash,
    bool p6JourneyParent, bool p6JourneyChild, bool p6JourneySeed,
    bool p6JourneyFinish, bool p6Parent, bool p6Child, bool p6Seed, bool p6Update);

#endif
