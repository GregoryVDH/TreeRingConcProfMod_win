setwd("D:/Cpp/of_win/apps/myApps/TreeRingConcProfMod_win/bin")
source("../launch_fct.R")

num_site
num_element
nTreeSite

launch_program(site = 1, tree = 1, element = 2, nTreeSite)

tab = read.csv(file = "data/inputCSV/concentrations_save.csv", header = TRUE, sep = ";")
for (elt in unique(tab$element)) {
  for (site in unique(tab$site)) {
    tab2 = tab[tab$element == elt & tab$site == site & tab$site_num == 1, ]
    tab2$site_num = 11
    tab2$num = 61
    tab = rbind(tab, tab2)
  }
}

tab = tab[order(tab$element, tab$site),]
write.table(tab, file = "data/inputCSV/concentrations.csv", sep = ";", row.names = FALSE, col.names = TRUE, quote = FALSE)
