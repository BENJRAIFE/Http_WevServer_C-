CXX = c++
CXXFLAGS = -Wall -Wextra -Werror  -std=c++98  
NAME = webserv

FILECPP = $(wildcard *.cpp)\
			$(wildcard network/*.cpp)\
			$(wildcard header/helper_function/*.cpp)\
			$(wildcard method/*.cpp)\
			$(wildcard Response/*.cpp)

OBJCXX = $(FILECPP:.cpp=.o)

all: $(NAME)

run: all clean
	@./webserv 



$(NAME) : $(OBJCXX)
	@$(CXX) $(CXXFLAGS) $(OBJCXX)  -o $(NAME)

%.o : %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJCXX)


fclean: clean
	rm -rf $(NAME)
re: fclean all
