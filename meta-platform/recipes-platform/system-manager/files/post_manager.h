#ifndef POST_MANAGER_H
#define POST_MANAGER_H

#include <string>
#include <vector>

enum class PostSeverity
{
    CRITICAL,
    WARNING,
    INFO
};

struct PostResult
{
    std::string testId;
    std::string description;
    PostSeverity severity;
    bool passed;
    std::string details;
};

class PostManager
{
public:
    bool runAllTests();

private:
    std::vector<PostResult> results;

    void addResult(
        const std::string& id,
        const std::string& description,
        PostSeverity severity,
        bool passed,
        const std::string& details
    );

    void checkCPU();
    void checkMemory();
    void checkRootFilesystem();
    void checkStorage();
    void checkEthernet();
    void checkUptime();
};

#endif
