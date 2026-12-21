#include "Company.h"
#include "CustomProject.h"
#include "StandardProject.h"
#include <gtest/gtest.h>
#include <stdexcept>

using namespace miit::construction;

namespace {
const Team team{"Орлов", {"Белов", "Морозов"}};
const ProjectPtr standard = std::make_shared<StandardProject>("Баня", 500000);
const ProjectPtr custom = std::make_shared<CustomProject>("Дом", 1500000, 20);
}

TEST(ProjectTest, PolymorphicPrices) {
    EXPECT_EQ(standard->getPrice(), 50000000);
    EXPECT_EQ(custom->getPrice(), 180000000);
    EXPECT_EQ(CustomProject("Баня", 101, 15).getPrice(), 11615);
}

TEST(ProjectTest, InvalidPrice) {
    EXPECT_THROW(StandardProject("Дом", 0), std::invalid_argument);
    EXPECT_THROW(CustomProject("Дом", 100, -1), std::invalid_argument);
}

namespace {
const std::map<int, Team> teams{{1, team}, {2, {"Петров", {"Волков"}}}};
const Company company{teams, {{1, "Иванов", standard, true},
                              {1, "Иванов", custom, false},
                              {2, "Смирнов", custom, true}}};
}

TEST(CompanyTest, Availability) {
    EXPECT_EQ(company.countFree(), 1u);
    EXPECT_EQ(company.countBusy(), 1u);
}

TEST(CompanyTest, CurrentJob) {
    const auto job = company.currentJob(1);
    ASSERT_TRUE(job);
    EXPECT_EQ(job->project, custom);
    EXPECT_FALSE(company.currentJob(2));
    EXPECT_THROW(company.currentJob(3), std::out_of_range);
}

TEST(CompanyTest, CurrentJobsByCustomer) {
    const auto jobs = company.getJobs("Иванов");
    ASSERT_EQ(jobs.size(), 1u);
    EXPECT_EQ(jobs.front().project, custom);
    EXPECT_TRUE(company.getJobs("Смирнов").empty());
}

TEST(CompanyTest, CompletedOnly) {
    EXPECT_EQ(company.getTotal("Иванов"), 50000000);
    EXPECT_EQ(company.getTotal("Смирнов"), 180000000);
    EXPECT_EQ(company.getTotal("Орлов"), 0);
    const Company several{teams, {{1, "Иванов", standard, true}, {2, "Иванов", custom, true}}};
    EXPECT_EQ(several.getTotal("Иванов"), 230000000);
}

TEST(CompanyTest, InvalidData) {
    EXPECT_THROW(Team("Орлов", {}), std::invalid_argument);
    EXPECT_THROW(Company(teams, {{3, "Иванов", standard, true}}), std::invalid_argument);
    EXPECT_THROW(Company(teams, {{1, "Иванов", standard, false},
                                {1, "Смирнов", custom, false}}), std::invalid_argument);
}
