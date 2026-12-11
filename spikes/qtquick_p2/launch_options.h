#ifndef RENTAL_STUDIO_LAUNCH_OPTIONS_H
#define RENTAL_STUDIO_LAUNCH_OPTIONS_H

class QCommandLineParser;

// Register the existing operator and native-test modes in their original order.
// Validation and dispatch remain with the application composition root.
void registerLaunchOptions(QCommandLineParser &parser);

#endif
