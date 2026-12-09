#pragma once
#include <cstdint>


/**
 *  WHAT WE NEED TO INCLUDE FIELDS
 *  - price would be C++ equivalent of BigDecimal
 *  - side  would be enum class because that has type saftey that we HAVE to use a specific type or else we leak
 *  - quantity of the order itself -would have to be long im not sure if theres a specific conversion to C++ for that
 *  - remainingQuantity we need to fill would have to match quatity's type so long
 *  - id of the order i know we used UUID in java, im sure theres an equivalent
 *  - timestamp of the order - java version had a timestam type not sure what we could do here
*/

/**
 *  RETHINK REPONSE:
 *  Price: signed because we can encounter errors and dont want to auto go to an extremely (small) large number placed number like -10000000000
 *  quantity: signed because same thing above
 *  remainingQuantity: we used signed this time because we know that remainingQuantity can only be positive
 *  Side side: this is our enum class that we determine what side we are on of the book
 *  ID: this is unsigned, we only need a unique identifier so that can be a single number that counts upward where we probably wouldnt ever run out of numbers lol
 *  fillQuantity: this is void and wouldnt return anything but should ensure that we change remainingQuantity 
*/

enum class Side { Buy, Sell }; //enums live outside the class itself


class Order {
public: 
  Order(int64_t price, int64_t quantity, Side side, uint64_t ID); //constructor: declared only

  
  void fillQuantity(int64_t filledQuantity); 
  
  uint64_t getID() const; //const = "this method doesnt modify the Order"
  int64_t getPrice() const;
  int64_t getQuantity() const;
  Side getSide() const; //this would return side in the actual implementation
  int64_t getRemainingQuantity() const; //still has const because we dont change it we just returning the value

private:
  // FIELDS: one line each, written as  type name_;
  // (the trailing _ marks a member, so it can't clash with a parameter or method name)

  // id: the counting number that identifies this order
     const uint64_t id_;
  // side: which side of the book, uses our enum
    const Side side_;
  // price: scaled whole number: Scale Factor = would use 4 decimals or (10,000) which covers sub penny equities 
    const int64_t price_;
  // quantity: the original size, never changes
    const int64_t quantity_;
  // remaining quantity: how much is still unfilled, only fill changes this
    int64_t remainingQuantity_;
};
