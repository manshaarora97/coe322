# plot.py: turns the numbers in the data/ folder into pictures.
# Run it from the project folder with:  python3 plot.py

# matplotlib is the library that draws charts.
import matplotlib
matplotlib.use("Agg")           # draw to files, not to a window (needed on a cluster)
import matplotlib.pyplot as plt  # "plt" is a short nickname for the plotting tools
import os

# Make a folder called "figures" to put the pictures in.
# exist_ok=True means: no error if the folder already exists.
os.makedirs("figures", exist_ok=True)


# ------------------------------------------------------------
# Chart 1: how many fake pages are needed to rank first?
# Each line of data/seo.txt looks like:   50 4
# which means: 50 fake pages, target page ended up at rank 4.
# ------------------------------------------------------------

fake_pages = []   # empty list for the first column
ranks = []        # empty list for the second column

file = open("data/seo.txt")     # open the file
for line in file:               # go through it one line at a time
    parts = line.split()        # cut the line into pieces at the spaces
    fake_pages.append(int(parts[0]))   # first piece -> fake_pages list (as a whole number)
    ranks.append(int(parts[1]))        # second piece -> ranks list
file.close()                    # always close a file when finished

plt.figure()                            # start a new, blank chart
plt.plot(fake_pages, ranks, "o-")       # draw dots joined by lines
plt.yscale("log")                       # log scale, because ranks go from thousands down to 1
plt.xlabel("Number of fake pages")      # label for the bottom axis
plt.ylabel("Rank of the target page (1 = best)")  # label for the side axis
plt.title("Figure 1: Effect of fake pages on rank")
plt.savefig("figures/seo.pdf")          # save the chart as a PDF


# ------------------------------------------------------------
# Chart 2: how long one click takes, linked structure vs matrix.
# Each line of data/size.txt looks like:   1000 32 311 39779
# which means: pages, iterations, linked time, matrix time.
# ------------------------------------------------------------

sizes = []
linked_times = []
matrix_times = []

file = open("data/size.txt")
for line in file:
    parts = line.split()
    sizes.append(int(parts[0]))             # number of pages
    linked_times.append(float(parts[2]))    # third column: linked time
    matrix_times.append(float(parts[3]))    # fourth column: matrix time
file.close()

plt.figure()
plt.plot(sizes, linked_times, "o-", label="Linked structure")   # label names the line in the legend
plt.plot(sizes, matrix_times, "s-", label="Dense matrix")
plt.xscale("log")           # both axes on log scales so the growth shows up clearly
plt.yscale("log")
plt.xlabel("Number of pages")
plt.ylabel("Time for one click (microseconds)")
plt.title("Figure 2: Time per click")
plt.legend()                # show the box that says which line is which
plt.savefig("figures/timing.pdf")


# ------------------------------------------------------------
# Chart 3: diameter of the web vs average links per page.
# Each line of data/links.txt looks like:
#   5 Most landings on one page: 22 Fully connected: 0 Diameter: 11
# The first piece is the number of links, the LAST piece is the diameter.
# ------------------------------------------------------------

links = []
diameters = []

file = open("data/links.txt")
for line in file:
    parts = line.split()
    links.append(int(parts[0]))         # first piece: average links
    diameters.append(int(parts[-1]))    # [-1] means "the last piece"
file.close()

plt.figure()
plt.plot(links, diameters, "o-")
plt.xlabel("Average links per page")
plt.ylabel("Diameter of the web")
plt.title("Figure 3: Diameter vs links per page")
plt.savefig("figures/diameter.pdf")

print("Done! Look in the figures folder.")
