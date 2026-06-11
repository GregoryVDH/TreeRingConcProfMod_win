if (!"processx" %in% rownames(installed.packages())) {
  install.packages("processx", dependencies = TRUE)
}
library(processx)

launch_program = function(site, tree, element, nTreeSite){
  if (nTreeSite != - 1) {
    current_dir = getwd()
    exec_name = "TreeRingConcProfMod_win.exe"
    
    payload = sprintf(
      '{\n "siteSelect": %d,\n "treeSelect": %d,\n "elementSelect": %d,\n "nTreeSite": %d\n}',
      site, tree, element, nTreeSite
    )
    
    json_filepath = "Rdata.json"
    writeLines(payload, json_filepath, useBytes = TRUE)
    
    message("Launching openFrameworks application...")
    result = processx::run(
      command = file.path(current_dir, exec_name),
      wd = current_dir,
      args = c(normalizePath(json_filepath)),
      echo = TRUE
    )
    return(result)
  } else {
    warning("Erreur dans le fichier concentrations.csv: données incomplètes")
  }
}

tab = read.csv(file = "data/inputCSV/concentrations.csv", sep = ";", header = TRUE)
num_site = data.frame(num = seq_len(length(unique(tab$site))), site = unique(tab$site))
num_element = data.frame(num = seq_len(length(unique(tab$element))), element = unique(tab$element))

nTreeSite = 0
for (site in num_site$site) {
  for (element in num_element$element) {
    t = tab[tab$site == site & tab$element == element,]
    if (nTreeSite == 0) {
      nTreeSite = length(unique(t$num))
    } else {
      if (nTreeSite != length(unique(t$num))) {
        nTreeSite = -1
      }
    }
  }
}

if (nTreeSite == -1) {
  warning("Erreur dans le fichier concentrations.csv: données incomplètes")
}
rm(tab, t)
