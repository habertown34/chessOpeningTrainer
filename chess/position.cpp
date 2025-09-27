#include "position.h"

#include <cstddef>
#include <algorithm>
#include <sstream>
#include <iostream>

#include "coordinate.h"
#include "pieces.h"

Position Position::initial() {
	Position initialPosition = Position::fromFEN(
		"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"
		);
	return initialPosition;
}

Position Position::makeMove(Move move) {
	Position newPosition = *this;
	Piece& piece = newPosition.getSquare(move.getStart())->get();
	// move piece to new square, overwrite existing
	newPosition.movePiece(move.getStart(), move.getEnd());

	// check castling
	if (piece.getType() == Piece::Type::KING) {
		if (this->whoToMove == Piece::Color::WHITE &&
			move.getStart() == Coordinate::fromAlgebraic("e1")) {
			if (move.getEnd() == Coordinate::fromAlgebraic("c1")) {
				newPosition.movePiece(Coordinate::fromAlgebraic("a1"), Coordinate::fromAlgebraic("d1"));

				newPosition.disableWhiteCastling();
			}
			if (move.getEnd() == Coordinate::fromAlgebraic("g1")) {
				newPosition.movePiece(Coordinate::fromAlgebraic("h1"), Coordinate::fromAlgebraic("f1"));

				newPosition.disableWhiteCastling();
			}
		}
		if (this->whoToMove == Piece::Color::BLACK &&
			move.getStart() == Coordinate::fromAlgebraic("e8")) {
			if (move.getEnd() == Coordinate::fromAlgebraic("c8")) {
				newPosition.movePiece(Coordinate::fromAlgebraic("a8"), Coordinate::fromAlgebraic("d8"));

				newPosition.disableBlackCastling();
			}
			if (move.getEnd() == Coordinate::fromAlgebraic("g8")) {
				newPosition.movePiece(Coordinate::fromAlgebraic("h8"), Coordinate::fromAlgebraic("f8"));

				newPosition.disableBlackCastling();
			}
		}
	}
	// disable castling if rook has moved
	if (this->whiteCanCastleLong && move.getStart() == Coordinate::fromAlgebraic("a1")) {
		newPosition.whiteCanCastleLong = false;
	}
	if (this->whiteCanCastleShort && move.getStart() == Coordinate::fromAlgebraic("a8")) {
		newPosition.whiteCanCastleShort = false;
	}
	if (this->blackCanCastleLong && move.getStart() == Coordinate::fromAlgebraic("a8")) {
		newPosition.blackCanCastleLong = false;
	}
	if (this->blackCanCastleShort && move.getStart() == Coordinate::fromAlgebraic("a8")) {
		newPosition.blackCanCastleShort = false;
	}

	// en passant
	if (this->enPassantSquare
		&& piece.getType() == Piece::Type::PAWN
		&& move.getEnd() == *this->enPassantSquare) {
		// remove e.p. captured pawn
		if (this->whoToMove == Piece::Color::WHITE) {
			newPosition.pieces.erase(Coordinate{move.getEnd().getFile(), 5});
		} else {
			newPosition.pieces.erase(Coordinate{move.getEnd().getFile(), 2});
		}
	}

	if (piece.getType() == Piece::Type::PAWN) {
		if (this->whoToMove == Piece::Color::WHITE && move.getEnd().getRank() == 3) {
			newPosition.enPassantSquare = Coordinate(move.getStart().getFile(), 2);
		} else if (this->whoToMove == Piece::Color::BLACK && move.getEnd().getRank() == 4) {
			newPosition.enPassantSquare = Coordinate(move.getStart().getFile(), 5);
		} else
			newPosition.enPassantSquare = {};
	}

	if (piece.getType() == Piece::Type::PAWN || this->getSquare(move.getEnd())) {
		newPosition.halfMoveClock = 0;
	} else {
		newPosition.halfMoveClock += 1;
	}

	if (this->whoToMove == Piece::Color::BLACK) {
		newPosition.moveNumber += 1;
		newPosition.whoToMove = Piece::Color::WHITE;
	} else {
		newPosition.whoToMove = Piece::Color::BLACK;
	}

	return newPosition;
}

bool Position::isLegalMove(Move move) {
	Piece& piece = getSquare(move.getStart())->get();
	// check if piece has right color and is on starting square
	if (piece.getColor() != this->whoToMove) 
		return false;
	if (this->getSquare(move.getStart()) 
	&& this->getSquare(move.getStart())->get().getColor() != this->whoToMove) 
		return false;
	
	// check if ending square is empty or opposite color
	if (this->getSquare(move.getEnd())
	&& this->getSquare(move.getEnd())->get().getColor() == piece.getColor())
		return false;
	
	// check if squares between start and end are empty
	for (Coordinate c : Coordinate::getBetween(move.getStart(), move.getEnd())) {
		if (this->pieces.contains(c))
			return false;
	}

	// check if piece can move to square
	std::vector<Coordinate> squares = getAttackedSquares(move.getStart());
	if (std::find(squares.begin(), squares.end(), move.getEnd()) == squares.end()) {
		return false;
	}

	// make sure own king is not in check
	Position newPosition = *this;
	newPosition.movePiece(move.getStart(), move.getEnd());
	if (newPosition.isCheck(piece.getColor())) {
		return false;
	}

	return true;
}

std::vector<Move> Position::getLegalMoves() {
	std::vector<Move> legalMoves;

	for (auto& entry : pieces) {
		if (entry.second->getColor() != whoToMove) 
			continue;
		
		std::vector<Coordinate> squares = getAttackedSquares(entry.first);
		for (Coordinate square : squares) {
			Position newPosition = *this;
			newPosition.movePiece(entry.first, square);
			if (!newPosition.isCheck(entry.second->getColor())) {
				bool isPromotion = entry.second->getType() == Piece::Type::PAWN
					&& (entry.second->getColor() == Piece::Color::WHITE && square.getRank() == 7
					|| entry.second->getColor() == Piece::Color::BLACK && square.getRank() == 0 );
				
				if (isPromotion) {
					legalMoves.push_back(Move{entry.first, square, Piece::Type::QUEEN});
					legalMoves.push_back(Move{entry.first, square, Piece::Type::ROOK});
					legalMoves.push_back(Move{entry.first, square, Piece::Type::BISHOP});
					legalMoves.push_back(Move{entry.first, square, Piece::Type::KNIGHT});
				} else {
					// TODO: castling check
					legalMoves.push_back(Move{entry.first, square});
				}
			}
		}

	}
	return legalMoves;
}

bool Position::isCheck(Piece::Color color) {
	for (auto& entry : this->pieces) {
		if (entry.second->getColor() == color) 
			continue;

		for (Coordinate c : getAttackedSquares(entry.first)) {
			if (c == getKingPosition(color))
				if (entry.second->getType() != Piece::Type::PAWN
				|| entry.first.getFile() != c.getFile())
					return true;
		}
	}

	return false;
}

bool Position::isCheckmate() {
	if (isCheck(whoToMove)) {
		if (getLegalMoves().size() == 0) {
			return true;
		}
	}
	return false;
}

Position Position::fromFEN(std::string fen) {
	int file = 0;
	int rank = 7;

	Position pos{};
	const std::string pieceNames = "PpKkQqRrBbNn";

	auto it = fen.begin();

	while (*it != ' ') {
		char c = *it;
		if (pieceNames.find(c) != std::string::npos) {
			auto piece = PieceFactory::fromFENChar(c);
			Coordinate coord = Coordinate{file, rank};
			pos.pieces.emplace(coord, std::move(piece));
			file++;
		} else if (c >= '0' && c <= '9') {
			int n = static_cast<int>(c - '0');
			file += n;
		} else if (c == '/') {
			rank--;
			file = 0;
		}
		it++;
	} 
	it++;

	if (*it == 'w')
		pos.whoToMove = Piece::Color::WHITE;
	else
		pos.whoToMove = Piece::Color::BLACK;
	it++;
	it++;

	pos.disableWhiteCastling();
	pos.disableBlackCastling();

	if (*it == '-') {
		it++;
	} else {
		while (*it != ' ') {
			switch(*it) {
				case 'K': pos.whiteCanCastleShort = true; break;
				case 'Q': pos.whiteCanCastleLong = true; break;
				case 'k': pos.blackCanCastleShort = true; break;
				case 'q': pos.blackCanCastleLong = true; break;
			}
			it++;
		}
	}
	it++;

	if (*it == '-') {
		pos.enPassantSquare = std::nullopt;
	} else {
		std::string square;
		square += *it;
		it++;
		square += *it;
		pos.enPassantSquare = Coordinate::fromAlgebraic(square);
	}
	it++;
	it++;

	std::string strClock;
	while (*it != ' ') {
		strClock += *it;
		it++;
	}
	pos.halfMoveClock = std::stoi(strClock);
	it++;

	std::string strNumber;
	while (it != fen.end()) {
		strNumber += *it;
		it++;
	}
	pos.moveNumber = std::stoi(strNumber);

	return pos;
}

std::string Position::toFEN() {
	std::string fen;

	int file;
	int rank;
	int emptySquares = 0;

	for(rank = 7; rank >= 0; rank--) {
		for (file = 0; file <= 7; file++) {
			auto piece = getSquare(Coordinate{file, rank});
			if (piece.has_value()) {
				if (emptySquares != 0) {
					char c = '0' + static_cast<char>(emptySquares);
					fen += c;
					emptySquares = 0;
				}
				fen += piece->get().getFENSymbol();
				continue;
			} else {
				emptySquares++;
			}
		}
		if (emptySquares != 0) {
			char c = '0' + static_cast<char>(emptySquares);
			fen += c;
			emptySquares = 0;
		}
		if (rank > 0) {
			fen += '/';
		}
	}

	fen += ' ';
	fen += whoToMove == Piece::Color::WHITE ? 'w' : 'b';
	fen += ' ';

	if (!whiteCanCastleLong && !whiteCanCastleShort
	&& !blackCanCastleLong && !blackCanCastleShort) {
		fen += '-';
	} else {
		if (whiteCanCastleShort) fen += 'K';
		if (whiteCanCastleLong) fen += 'Q';
		if (blackCanCastleShort) fen += 'k';
		if (blackCanCastleLong) fen += 'q';
	}
	fen += ' ';

	if (enPassantSquare.has_value()) {
		fen += enPassantSquare->getAlgebraic();
	} else {
		fen += '-';
	}
	fen += ' ';

	fen += std::to_string(halfMoveClock);
	fen += ' ';

	fen += std::to_string(moveNumber);

	return fen;
}

std::string Position::moveToAlgebraic(Move move) {
	Piece& piece = getSquare(move.getStart())->get();

	if (isWhiteLongCastling(move) || isBlackLongCastling(move)) return "O-O-O";
	if (isWhiteShortCastling(move) || isBlackShortCastling(move)) return "O-O";

	std::string notation;
	if (piece.getType() != Piece::Type::PAWN)
		notation += getAsciiSymbol(piece.getType()); 
	
	if (piece.getType() != Piece::Type::PAWN
	&& piece.getType() != Piece::Type::KING) {
		std::vector<Coordinate> samePieces;
		for (auto& entry : pieces) {
			if (entry.second->getColor() == piece.getColor()
			&& entry.second->getType() == piece.getType()
			&& entry.first != move.getStart()) {
				samePieces.push_back(entry.first);
			}
		}

		if (samePieces.size() >= 1) {
			for (auto it = samePieces.begin(); it != samePieces.end(); ) {
				std::vector<Coordinate> attackedSquares = getAttackedSquares(*it);
				if (std::find(attackedSquares.begin(), attackedSquares.end(), move.getEnd()) == attackedSquares.end()) {
					samePieces.erase(it);
				} else {
					++it;
				}
			}

			if (samePieces.size() >= 1) {
				bool sameFile = false;
				bool sameRank = false;

				for (auto checkPiece : samePieces) {
					if (checkPiece.getFile() == move.getStart().getFile()) 
						sameFile = true;
					if (checkPiece.getRank() == move.getStart().getRank()) 
						sameRank = true;
				}

				if (!sameFile) 
					notation += move.getStart().getFileChar();
				else if (!sameRank) 
					notation += move.getStart().getRankChar();
				else 
					notation += move.getStart().getAlgebraic();
				
			}
		}
	}
	
	if (pieces.contains(move.getEnd())) { // is capture
		if (piece.getType() == Piece::Type::PAWN)
			notation += move.getStart().getFileChar();
		
		notation += 'x';
	}
	
	notation += move.getEnd().getAlgebraic();

	if (move.isPromotion()) {
		notation += '=';
		notation += getAsciiSymbol(*move.getPromotionPiece());
	}

	return notation;
}

Move Position::algebraicToMove(std::string notation) {
	auto it = notation.begin();

	const std::string pieceNames = "KQRBN";
	std::shared_ptr<Piece> piece;

	if (notation == "O-O") {
		Coordinate from = whoToMove == Piece::Color::WHITE
			? Coordinate::fromAlgebraic("e1")
			: Coordinate::fromAlgebraic("e8");
		Coordinate to = whoToMove == Piece::Color::WHITE
			? Coordinate::fromAlgebraic("g1")
			: Coordinate::fromAlgebraic("g8");
		return Move{from, to};
	}
	if (notation == "O-O-O") {
		Coordinate from = whoToMove == Piece::Color::WHITE
			? Coordinate::fromAlgebraic("e1")
			: Coordinate::fromAlgebraic("e8");
		Coordinate to = whoToMove == Piece::Color::WHITE
			? Coordinate::fromAlgebraic("c1")
			: Coordinate::fromAlgebraic("c8");
		return Move{from, to};
	}

	bool isPromotion = notation.find('=') != std::string::npos;
	bool isCapture = notation.find('x') != std::string::npos;
	int moveLengthWithoutPromotion = isPromotion ? notation.length() - 2 : notation.length();

	Coordinate targetSquare = isPromotion
		? Coordinate::fromAlgebraic(notation.substr(notation.length() - 4, notation.length() - 2))
		: Coordinate::fromAlgebraic(notation.substr(notation.length() - 2));

	if (pieceNames.find(*it) != std::string::npos) {
		piece = PieceFactory::fromAscii(*it, whoToMove);
		
		std::string disambiguation;
		if (isCapture)
			disambiguation = notation.substr(2, moveLengthWithoutPromotion - 4);
		else
			disambiguation = notation.substr(1, moveLengthWithoutPromotion - 3);
		
		bool fileDisambiguated = false;
		bool rankDisambiguated = false;

		if (disambiguation.length() == 2) {
			fileDisambiguated = true;
			rankDisambiguated = true;
		} else if (disambiguation.length() == 1 && disambiguation[0] >= 'a' && disambiguation[0] <= 'h') {
			fileDisambiguated = true;
		} else if (disambiguation.length() == 1 && disambiguation[0] >= '1' && disambiguation[0] <= '8') {
			rankDisambiguated = true;
		}
		
		std::vector<Coordinate> candidatePieces;
		for (auto& p : pieces) {
			if (p.second->getColor() == whoToMove
			&& p.second->getType() == piece->getType()) {
				candidatePieces.push_back(p.first);
			}
		}

		if (candidatePieces.size() == 1) {
			return Move{
				candidatePieces[0],
				targetSquare
			};
		}

		for (auto jt = candidatePieces.begin(); jt != candidatePieces.end(); jt++) {
			Coordinate c = *jt;

			auto attackedSquares = getAttackedSquares(c);

			if (std::find(attackedSquares.begin(), attackedSquares.end(), targetSquare) == attackedSquares.end()) {
				continue;
			}

			if (fileDisambiguated) {
				char file = disambiguation[0];
				if (c.getFileChar() != file) {
					continue;
				}
			}

			if (rankDisambiguated) {
				char rank;
				if (disambiguation.length() == 2)
					rank = disambiguation[1];
				else
					rank = disambiguation[0];
				
				if (c.getRankChar() != rank) {
					continue;
				}
			}

			return Move{
				c,
				targetSquare
			};
		}
		
	}
	else { // pawn move
		char file = notation[0];

		for (auto& entry : pieces) {
			if (entry.second->getType() == Piece::Type::PAWN
			& entry.second->getColor() == whoToMove) {
				auto attackedSquares = getAttackedSquares(entry.first);

				if (std::find(attackedSquares.begin(), attackedSquares.end(), targetSquare) == attackedSquares.end()) {
					if (isPromotion) {
						char promotionPieceChar = notation[notation.length() - 1];
						Piece::Type promotionPiece = fromAsciiSymbol(promotionPieceChar);

						return Move{
							entry.first,
							targetSquare,
							promotionPiece
						};
					}

					return Move{
						entry.first,
						targetSquare
					};
				}
			}
		}
	}
	throw std::invalid_argument("Invalid move");
}

void Position::printUnicodeBoard() {
	std::cout << "+ - + - + - + - + - + - + - + - +" << std::endl;
	for (int rank = 7; rank >= 0; rank--) {
		std::cout << "+";
		for (int file = 0; file <= 7; file++) {
			if (getSquare(Coordinate{file, rank}).has_value()) {
				std::cout << " ";
				std::cout << getSquare(Coordinate{file, rank})->get().getFENSymbol();
				std::cout << " |";
			} else {
				std::cout << "   |";
			}
		}
		std::cout << std::endl;
		std::cout << "+ - + - + - + - + - + - + - + - +" << std::endl;
	}
}

Position::Position() = default;

void Position::disableWhiteCastling() {
	this->whiteCanCastleLong = false;
	this->whiteCanCastleShort = false;
}

void Position::disableBlackCastling() {
	this->blackCanCastleLong = false;
	this->blackCanCastleShort = false;
}

std::optional<std::reference_wrapper<Piece>> Position::getSquare(const Coordinate& coord) {
	if (this->pieces.contains(coord)) {
		return *(this->pieces[coord]);
	} else {
		return std::nullopt;
	}
}

void Position::movePiece(const Coordinate& from, const Coordinate& to) {
	if (pieces.contains(to)) {
		pieces[to] = std::move(pieces[from]);
	} else {
		pieces.emplace(to, std::move(this->pieces[from]));
	}
	this->pieces.erase(from);
}

Coordinate Position::getKingPosition(Piece::Color color) {
	for (auto& entry : pieces) {
		if (entry.second->getType() == Piece::Type::KING
		&& entry.second->getColor() == color) {
			return entry.first;
		}
	}
	throw std::logic_error("No king on board");
}

std::vector<Coordinate> Position::getAttackedSquares(const Coordinate& coord) {
	Piece& piece = *pieces[coord];

	std::vector<Coordinate> attackableSquares = piece.getMovableSquares(coord);
	std::vector<Coordinate> attackedSquares;

	for (Coordinate c : attackableSquares) {
		// all squares between coord and c need to be empty
		std::vector<Coordinate> between = Coordinate::getBetween(c, coord);

		bool noBetween = true;
		for (Coordinate square : between) {
			if (pieces.contains(square)) {
				noBetween = false;
				break;
			}
		}
		
		if (!noBetween)
			continue;

		if (piece.getType() == Piece::Type::PAWN) {
			bool isCapture = c.getFile() != coord.getFile();
			if (isCapture && !pieces.contains(c))
				continue;
			if (!isCapture && pieces.contains(c))
				continue;
		}

		if (pieces.contains(c) && pieces[c]->getColor() == piece.getColor())
			continue;
		
		Move move = Move{coord, c};
		if (isCastling(move)) {
			if (isCheck(whoToMove))
				continue;
			
			Position ifKingWasMovedOneSquare = *this;
			Coordinate oneSquareKingMove = Coordinate{c.getFile() == 6 ? 5 : 3, c.getRank()};
			Move kingMove = Move{coord, oneSquareKingMove};
			ifKingWasMovedOneSquare.makeMove(kingMove);
			if (ifKingWasMovedOneSquare.isCheck(whoToMove)) {
				continue;
			}
		}

		attackedSquares.push_back(c);
	}

	return attackedSquares;
}

bool Position::isWhiteShortCastling(Move move) {
	if (pieces.contains(move.getStart()) 
	&& pieces[move.getStart()]->getType() == Piece::Type::KING) {
		if (move.getStart() == Coordinate::fromAlgebraic("e1")
		&& move.getEnd() == Coordinate::fromAlgebraic("g1")) {
			return true;
		} else return false;
	}
	return false;
}

bool Position::isWhiteLongCastling(Move move) {
	if (pieces.contains(move.getStart()) 
	&& pieces[move.getStart()]->getType() == Piece::Type::KING) {
		if (move.getStart() == Coordinate::fromAlgebraic("e1")
		&& move.getEnd() == Coordinate::fromAlgebraic("c1")) {
			return true;
		} else return false;
	}
	return false;
}

bool Position::isBlackShortCastling(Move move) {
	if (pieces.contains(move.getStart()) 
	&& pieces[move.getStart()]->getType() == Piece::Type::KING) {
		if (move.getStart() == Coordinate::fromAlgebraic("e8")
		&& move.getEnd() == Coordinate::fromAlgebraic("g8")) {
			return true;
		} else return false;
	}
	return false;
}

bool Position::isBlackLongCastling(Move move) {
	if (pieces.contains(move.getStart()) 
	&& pieces[move.getStart()]->getType() == Piece::Type::KING) {
		if (move.getStart() == Coordinate::fromAlgebraic("e8")
		&& move.getEnd() == Coordinate::fromAlgebraic("c8")) {
			return true;
		} else return false;
	}
	return false;
}

bool Position::isCastling(Move move) {
	return isWhiteLongCastling(move) || isWhiteShortCastling(move)
		|| isBlackLongCastling(move) || isBlackShortCastling(move);
}