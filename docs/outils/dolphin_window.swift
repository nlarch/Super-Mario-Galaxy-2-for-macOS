import CoreGraphics
let l = CGWindowListCopyWindowInfo([.optionAll], kCGNullWindowID) as! [[String: Any]]
for w in l {
  if (w["kCGWindowOwnerName"] as? String)?.hasPrefix(CommandLine.arguments.count > 1 ? CommandLine.arguments[1] : "Dolphin") == true, let n = w["kCGWindowName"] as? String, !n.isEmpty, n.contains(CommandLine.arguments.count > 2 ? CommandLine.arguments[2] : "JIT") {
    print(w["kCGWindowNumber"] as! Int); break
  }
}
