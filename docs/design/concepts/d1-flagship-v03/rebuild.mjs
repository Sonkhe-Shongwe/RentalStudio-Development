// Run from any cwd using Node.js 22. Reads original repository assets automatically.
// Produces self-contained SVGs in a separate generated directory; does not touch original assets.
import {readFileSync,mkdirSync,writeFileSync} from "node:fs";
import {fileURLToPath} from "node:url";
import {build} from "./generate.mjs";
const here=new URL("./",import.meta.url);
const root=new URL("../../../../",here);
const read=(path,mime)=>"data:"+mime+";base64,"+readFileSync(new URL(path,root)).toString("base64");
const hrefs={ranger:read("assets/ford_ranger.jpg","image/jpeg"),logo:read("docs/design/brand/references/rent_in_motion_precision_in_every_mile.png","image/png")};
const out=new URL("./generated/",here);mkdirSync(out,{recursive:true});
const compact=svg=>svg.replace(/ href="data:[^"]+"(?= xlink:href="data:)/g,"");
writeFileSync(new URL("flagships.svg",out),compact(build(hrefs)));
for(const name of ["obsidian","precision","atelier"])writeFileSync(new URL(name+".svg",out),compact(build(hrefs,name)));
console.log("Generated self-contained vector studies in "+fileURLToPath(out));
