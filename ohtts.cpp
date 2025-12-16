#include "ohtts.h"


std::vector<std::string>ohtts::requestToPath(const std::string& req) {
	if (!req.starts_with("GET ")){
		return {};
	}
	std::vector<std::string> res;
	std::string sres(req,4,req.find(' ',4)-4);
	// IDKK
	if (sres.ends_with('/'))sres.erase(sres.size()-1);
	size_t off{};
	size_t cur{};
	size_t next{};	
	next = sres.find('/', off);
	while (1) {
		cur = next;
		next = sres.find('/', off+1);
		if (next == std::string::npos) {
			break;
		}

		res.emplace_back(sres.substr(cur,next-cur-1));
		off = cur;
	}
	//for (std::string s : res) {
	//	std::cout << s << std::endl;
	//}
	return res;
}
