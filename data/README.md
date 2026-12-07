When run, the project begins by loading all the data from the data file used, bikeshare.csv, and gets the total number of years all the data is spread across, which in this case is 12 years, and finally gives the user 8 options to use 8 separate functions, each either changing the data or outputting the data.

Options 1 and 2 are identical in the sense of what they show the user; both print out the data from the first year found to the last year found; in our data's case, the years are 2015-2026. The key difference is that option 1 prints the data out using the Map algorithm, and option 2 prints the data using the Linked List algorithm.

Options 3 and 4 also are similar in the sense that their purpose is to search for a year or years and the year(s) data. Option 3 prompts the user to enter a single year that is in the original data file, and then it outputs that year's statistics. Option 4 does the same thing, but instead of being for just one year, it prints out the statistics for a year range, for example, the statistics for years 2019-2022.

Option 5 allows the user to insert a record by letting the user insert the following statistics: (City, State, year, docked count, docked system name, dockless count, dockless system name, scooter count, scooter system name). Once the user enters the data, the program adds the record to the list of current records and changes the docked, dockless, and scooter counts to whatever the user puts for each, plus what those statistics were prior to the insertion.

Option 6 allows the user to experience an update function in action by updating the scooter count for a certain (city, state, year). The user enters what City and State and Year they are trying to update a scooter count for, and if that record is in the original dataset of records, then the record is updated; otherwise, nothing happens due to the record not being found.

Option 7 runs a benchmark experiment; it creates (1000, 5000, 10000, 50000, 100000) fake records and runs it to compare the speed of (vectors vs linked lists vs maps) and see which data structure goes through all "dummy" records the fastest.

Option 8 allows the user to just end the program and exit.
