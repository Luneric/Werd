/**
 * Unit Tests for the Werd class
 **/

#include <gtest/gtest.h>
#include <string>
#include "Werd.h"

using std::string;

class WerdTest : public ::testing::Test
{
protected:
	WerdTest() {}			   // constructor runs before each test
	virtual ~WerdTest() {}	   // destructor cleans up after tests
	virtual void SetUp() {}	   // sets up before each test (after constructor)
	virtual void TearDown() {} // clean up after each test, (before destructor)
};

// constructor

TEST_F(WerdTest, NewGameHasZeroGuesses)
{
	Werd game("Secret");
	EXPECT_EQ(0u, game.guesses());
}

// guess return value

TEST_F(WerdTest, GuessCorrectWordReturnsTrue)
{
	Werd game("Secret");
	EXPECT_TRUE(game.guess("Secret"));
}

TEST_F(WerdTest, GuessWrongWordSameLengthReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Sekret"));
}

TEST_F(WerdTest, GuessCompletelyDifferentSameLengthReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("zzzzzz"));
}

TEST_F(WerdTest, GuessDifferingOnlyInFirstLetterReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Tecret"));
}

TEST_F(WerdTest, GuessDifferingOnlyInLastLetterReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Secres"));
}

TEST_F(WerdTest, GuessLowercaseVersionReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("secret"));
}

TEST_F(WerdTest, GuessUppercaseVersionReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("SECRET"));
}

TEST_F(WerdTest, GuessShorterWordReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Secre"));
}

TEST_F(WerdTest, GuessLongerWordReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess("Secrets"));
}

TEST_F(WerdTest, GuessEmptyWordReturnsFalse)
{
	Werd game("Secret");
	EXPECT_FALSE(game.guess(""));
}

TEST_F(WerdTest, GuessWithSymbolsCorrectReturnsTrue)
{
	Werd game("a b-c!");
	EXPECT_TRUE(game.guess("a b-c!"));
}

TEST_F(WerdTest, GuessWithSymbolsWrongReturnsFalse)
{
	Werd game("a b-c!");
	EXPECT_FALSE(game.guess("a b-c?"));
}

TEST_F(WerdTest, GuessSingleLetterCorrectReturnsTrue)
{
	Werd game("x");
	EXPECT_TRUE(game.guess("x"));
}

TEST_F(WerdTest, GuessSingleLetterWrongReturnsFalse)
{
	Werd game("x");
	EXPECT_FALSE(game.guess("y"));
}

TEST_F(WerdTest, GuessEmptySecretEmptyGuessReturnsTrue)
{
	Werd game("");
	EXPECT_TRUE(game.guess(""));
}

TEST_F(WerdTest, GuessEmptySecretNonEmptyGuessReturnsFalse)
{
	Werd game("");
	EXPECT_FALSE(game.guess("a"));
}

// guess counting

TEST_F(WerdTest, GuessCorrectWordIncrementsCount)
{
	Werd game("Secret");
	game.guess("Secret");
	EXPECT_EQ(1u, game.guesses());
}

TEST_F(WerdTest, GuessWrongWordSameLengthIncrementsCount)
{
	Werd game("Secret");
	game.guess("Sekret");
	EXPECT_EQ(1u, game.guesses());
}

TEST_F(WerdTest, GuessShorterWordDoesNotIncrementCount)
{
	Werd game("Secret");
	game.guess("Secre");
	EXPECT_EQ(0u, game.guesses());
}

TEST_F(WerdTest, GuessLongerWordDoesNotIncrementCount)
{
	Werd game("Secret");
	game.guess("Secrets");
	EXPECT_EQ(0u, game.guesses());
}

TEST_F(WerdTest, GuessEmptyWordDoesNotIncrementCount)
{
	Werd game("Secret");
	game.guess("");
	EXPECT_EQ(0u, game.guesses());
}

TEST_F(WerdTest, GuessMultipleGuessesAreCounted)
{
	Werd game("Secret");
	game.guess("aaaaaa");
	game.guess("bbbbbb");
	game.guess("cccccc");
	EXPECT_EQ(3u, game.guesses());
}

// guess limit (length of the secret)

TEST_F(WerdTest, GuessCountReachesLimit)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	EXPECT_EQ(2u, game.guesses());
}

TEST_F(WerdTest, GuessCountDoesNotPassLimit)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	game.guess("zz");
	EXPECT_EQ(2u, game.guesses());
}

TEST_F(WerdTest, GuessCountStopsAtOneForSingleLetterSecret)
{
	Werd game("x");
	game.guess("a");
	game.guess("b");
	EXPECT_EQ(1u, game.guesses());
}

TEST_F(WerdTest, GuessCountStopsAtFourForFourLetterSecret)
{
	Werd game("abcd");
	game.guess("zzzz");
	game.guess("zzzz");
	game.guess("zzzz");
	game.guess("zzzz");
	game.guess("zzzz");
	EXPECT_EQ(4u, game.guesses());
}

TEST_F(WerdTest, GuessCorrectWordAfterLimitReturnsTrue)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	EXPECT_TRUE(game.guess("ab"));
}

TEST_F(WerdTest, GuessWrongWordAfterLimitReturnsFalse)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	EXPECT_FALSE(game.guess("zz"));
}

TEST_F(WerdTest, GuessCorrectWordAfterLimitDoesNotIncrementCount)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("yy");
	game.guess("ab");
	EXPECT_EQ(2u, game.guesses());
}

TEST_F(WerdTest, GuessWrongLengthDoesNotUseUpLimit)
{
	Werd game("ab");
	game.guess("xx");
	game.guess("nope");
	game.guess("yy");
	EXPECT_EQ(2u, game.guesses());
}

// distance

TEST_F(WerdTest, DistanceIdenticalIsZero)
{
	Werd game("Secret");
	EXPECT_EQ(0u, game.distance("Secret"));
}

TEST_F(WerdTest, DistanceOneDifferenceInMiddleIsOne)
{
	Werd game("Secret");
	EXPECT_EQ(1u, game.distance("Sekret"));
}

TEST_F(WerdTest, DistanceDifferenceAtFirstPositionIsOne)
{
	Werd game("Secret");
	EXPECT_EQ(1u, game.distance("Tecret"));
}

TEST_F(WerdTest, DistanceDifferenceAtLastPositionIsOne)
{
	Werd game("Secret");
	EXPECT_EQ(1u, game.distance("Secres"));
}

TEST_F(WerdTest, DistanceTwoDifferencesIsTwo)
{
	Werd game("Secret");
	EXPECT_EQ(2u, game.distance("Sxcrxt"));
}

TEST_F(WerdTest, DistanceThreeDifferencesIsThree)
{
	Werd game("Secret");
	EXPECT_EQ(3u, game.distance("Sxcxxt"));
}

TEST_F(WerdTest, DistanceAllDifferentIsSecretLength)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance("zzzzzz"));
}

TEST_F(WerdTest, DistanceIsCaseSensitive)
{
	Werd game("Secret");
	EXPECT_EQ(1u, game.distance("secret"));
}

TEST_F(WerdTest, DistanceIsPositionBasedNotLetterBased)
{
	Werd game("abc");
	EXPECT_EQ(3u, game.distance("bca"));
}

TEST_F(WerdTest, DistanceShorterGuessReturnsSecretLength)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance("Secre"));
}

TEST_F(WerdTest, DistanceLongerGuessReturnsSecretLength)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance("Secrets"));
}

TEST_F(WerdTest, DistanceEmptyGuessReturnsSecretLength)
{
	Werd game("Secret");
	EXPECT_EQ(6u, game.distance(""));
}

TEST_F(WerdTest, DistanceEmptySecretEmptyGuessIsZero)
{
	Werd game("");
	EXPECT_EQ(0u, game.distance(""));
}

TEST_F(WerdTest, DistanceEmptySecretNonEmptyGuessIsZero)
{
	Werd game("");
	EXPECT_EQ(0u, game.distance("abc"));
}

TEST_F(WerdTest, DistanceDoesNotCountAsGuess)
{
	Werd game("Secret");
	game.distance("zzzzzz");
	EXPECT_EQ(0u, game.guesses());
}